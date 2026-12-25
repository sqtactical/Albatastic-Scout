/* Albatastic Scout v2.1 - ATtiny1616: configura el BQ25798 y mantiene activo su MPPT.
 *
 * El ATtiny se alimenta de REGN, que solo existe con sol: arranca cada manana y se apaga cada noche.
 * El BQ25798 pierde EN_MPPT al anochecer y tambien si la bateria baja de VSYSMIN; por eso se revisa cada 4 s.
 *
 * Pines: PA1 = SDA, PA2 = SCL (TWI alternativo), PA3 = INT (no se usa), PB3 = LED2 "MPPT" (activo a nivel bajo), PA0 = UPDI.
 * Compilar:  avr-gcc -mmcu=attiny1616 -Os -Wall -o scout.elf attiny1616_mppt.c && avr-objcopy -O ihex scout.elf scout.hex
 * Grabar por UPDI en TP1 (VCC, 5 V), TP2 (UPDI) y TP3 (GND). Fusibles de fabrica.
 * SIN PROBAR en hardware.
 */
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>

#define BQ 0x6B

/* Ajustes */
#define ICHG_MA  2000   /* corriente maxima de carga: dos 18650 en paralelo. El panel suele limitar antes */
#define VSYSMIN  0x02   /* REG00: 2,5 V + 2 x 250 mV = 3,0 V. Por debajo de este voltaje el BQ no permite MPPT */
#define MPPT_CFG 0x8B   /* REG15: VOC_PCT = 81,25 %, VOC_DLY = 300 ms, VOC_RATE = 2 min, EN_MPPT = 1 */
#define CTRL1    0x80   /* REG10: watchdog desactivado, VAC_OVP = 26 V */

ISR(RTC_PIT_vect) { RTC.PITINTFLAGS = RTC_PI_bm; }

/* --- TWI por sondeo, 100 kHz, con limite de espera para no quedarse bloqueado --- */
static uint8_t wait(uint8_t mask) {
    for (uint16_t n = 5000; n; n--) {
        uint8_t s = TWI0.MSTATUS;
        if (s & (TWI_BUSERR_bm | TWI_ARBLOST_bm)) return 0;
        if (s & mask) return 1;
    }
    return 0;
}

static uint8_t stop(uint8_t ok) {
    TWI0.MCTRLB = TWI_MCMD_STOP_gc;
    if (!ok) {                       /* deja el bus libre tras un error */
        TWI0.MCTRLB = TWI_FLUSH_bm;
        TWI0.MSTATUS = TWI_BUSSTATE_IDLE_gc | TWI_BUSERR_bm | TWI_ARBLOST_bm;
    }
    return ok;
}

static uint8_t put(uint8_t v) {
    TWI0.MDATA = v;
    return wait(TWI_WIF_bm) && !(TWI0.MSTATUS & TWI_RXACK_bm);
}

static uint8_t start(uint8_t reg) {
    TWI0.MADDR = BQ << 1;
    return wait(TWI_WIF_bm) && !(TWI0.MSTATUS & TWI_RXACK_bm) && put(reg);
}

static uint8_t rd(uint8_t reg, uint8_t *d, uint8_t n) {
    if (!start(reg)) return stop(0);
    TWI0.MADDR = (BQ << 1) | 1;
    while (n--) {
        if (!wait(TWI_RIF_bm)) return stop(0);      /* un NACK activa WIF, no RIF: sale por limite de espera */
        if (n) { *d++ = TWI0.MDATA; TWI0.MCTRLB = TWI_ACKACT_ACK_gc | TWI_MCMD_RECVTRANS_gc; }
        else   { TWI0.MCTRLB = TWI_ACKACT_NACK_gc; *d++ = TWI0.MDATA; TWI0.MCTRLB = TWI_ACKACT_NACK_gc | TWI_MCMD_STOP_gc; }
    }
    return 1;
}

static uint8_t wr(uint8_t reg, const uint8_t *d, uint8_t n) {
    uint8_t ok = start(reg);
    while (ok && n--) ok = put(*d++);
    return stop(ok);
}

/* escribe solo si hace falta */
static uint8_t keep(uint8_t reg, uint8_t mask, uint8_t val) {
    uint8_t v;
    if (!rd(reg, &v, 1)) return 0;
    if ((v & mask) == val) return 1;
    v = (v & ~mask) | val;
    return wr(reg, &v, 1);
}

static void led(uint8_t on) { if (on) PORTB.OUTCLR = PIN3_bm; else PORTB.OUTSET = PIN3_bm; }

int main(void) {
    /* pines sin usar: entrada con el buffer apagado (minimo consumo) */
    for (uint8_t i = 0; i < 8; i++) {
        if (i > 2) (&PORTA.PIN0CTRL)[i] = PORT_ISC_INPUT_DISABLE_gc;
        if (i != 3) (&PORTB.PIN0CTRL)[i] = PORT_ISC_INPUT_DISABLE_gc;
        (&PORTC.PIN0CTRL)[i] = PORT_ISC_INPUT_DISABLE_gc;
    }
    led(0); PORTB.DIRSET = PIN3_bm;

    PORTMUX.CTRLB = PORTMUX_TWI0_ALTERNATE_gc;
    TWI0.MBAUD = 12;                                /* 20 MHz / 6 -> unos 98 kHz */
    TWI0.MCTRLA = TWI_ENABLE_bm;
    TWI0.MSTATUS = TWI_BUSSTATE_IDLE_gc;

    RTC.CLKSEL = RTC_CLKSEL_INT32K_gc;              /* despierta una vez por segundo */
    while (RTC.PITSTATUS & RTC_CTRLBUSY_bm) {}
    RTC.PITINTCTRL = RTC_PI_bm;
    RTC.PITCTRLA = RTC_PERIOD_CYC32768_gc | RTC_PITEN_bm;
    set_sleep_mode(SLEEP_MODE_PWR_DOWN);
    sei();

    static const uint8_t ichg[2] = { (ICHG_MA / 10) >> 8, (ICHG_MA / 10) & 0xFF };
    uint8_t tick = 0, hiz = 0, err = 0;

    for (;;) {
        sleep_mode();
        if (hiz) hiz--;
        if (err) PORTB.OUTTGL = PIN3_bm;            /* parpadeo = no hay comunicacion con el BQ */
        if (++tick & 3) continue;

        uint8_t c[2], f[2], st, m = 0;
        uint8_t ok = keep(0x10, 0x3F, CTRL1 & 0x3F) /* primero el watchdog: si no, a los 40 s borra ICHG */
                  && keep(0x00, 0x3F, VSYSMIN)
                  && rd(0x03, c, 2);
        if (ok && (c[0] != ichg[0] || c[1] != ichg[1])) ok = wr(0x03, ichg, 2);

        /* Al amanecer el panel no da ni 10 mA y el BQ se pone en HIZ 7 minutos: se le pide reintentar cada minuto.
           No se toca si el motivo es un cortocircuito o una sobretension (FAULT_Status_0/1). */
        ok = ok && rd(0x20, f, 2) && rd(0x1B, &st, 1);
        if (ok && (st & 1) && !hiz && !(f[0] & 0x7F) && !(f[1] & 0xF0)) {
            ok = keep(0x0F, 0x04, 0x00); hiz = 60;
        }
        /* MPPT: se reescribe si el BQ lo ha borrado; si la bateria esta por debajo de VSYSMIN no lo acepta y se reintenta */
        ok = ok && keep(0x15, 0xFF, MPPT_CFG) && rd(0x15, &m, 1);
        err = !ok;
        led(ok && (m & 1));
    }
}
