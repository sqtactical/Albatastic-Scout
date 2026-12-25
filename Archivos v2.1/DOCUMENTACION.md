# Documentación técnica / Technical documentation

Válida para la Scout v2.1 y la Scout 2.4G v2.1. Solo cambian las radios.
*Applies to both Scout v2.1 and Scout 2.4G v2.1. Only the radios differ.*

## Alimentación / Power

```
Panel -> D1 -> BQ25798 -+-> VSYS -> ON/OFF -+-> TPS63020 -> Radio (3.3 / 5 V)
                        |                   +-> Pro Micro -> 3V3 -> E80, HT-RA62, BME280, GPS, I2C
                        +-> BMS 1S -> 2x 18650
```

El interruptor corta el nodo, no el cargador. / *The switch cuts the node, not the charger.*

| Bloque / Block | Datos / Data |
| :--- | :--- |
| Panel | 12 o 18 V nominales, Voc máx. 24 V / *12 or 18 V nominal, 24 V max. Voc* |
| BQ25798 | 1S, 4,2 V, 750 kHz, hasta 2 A con el firmware / *up to 2 A with the firmware* |
| NTC de carga / *Charge NTC* | Permite cargar entre unos 0 y 60 °C / *Charging allowed from about 0 to 60 °C* |
| TPS63020 | 3,28 V (JP1 abierto / *open*), 4,94 V (JP1 cerrado / *closed*) |
| JP2 PWM | Cerrado: PWM fijo, menos rizado y más consumo / *Closed: fixed PWM, less ripple, more consumption* |

## Conectores / Connectors

| Conector / Connector | Pines / Pins |
| :--- | :--- |
| J1 Panel | PH 2 mm, 2 pines. Polaridad en la placa / *Polarity marked on the board* |
| J2 GPS | VCC (3,3 V conmutados / *switched*), GND, TX, RX, PPS (sin conectar / *not connected*) |
| J3 I2C (Qwiic) | GND, 3V3, SDA, SCL |
| J4 I2C | 3V3, GND, SCL, SDA |
| TP1-TP3 | VCC, UPDI, GND del ATtiny1616 |

Los rótulos TX y RX del GPS se leen desde el módulo: el TX del GPS va al pad TX. / *GPS TX and RX labels are from the module's side: GPS TX goes to the TX pad.*

| Señal GPS / GPS signal | nRF52840 |
| :--- | :--- |
| TX del GPS (entrada del MCU / *MCU input*) | P0.22 |
| RX del GPS (salida del MCU / *MCU output*) | P0.20 |
| Alimentación, activa a nivel alto / *Power enable, active high* | P0.24 |

## LED

| LED | Significado / Meaning |
| :--- | :--- |
| CARGA | Estado de carga del BQ25798 / *BQ25798 charge status* |
| MPPT fijo / *steady* | MPPT activo / *MPPT enabled* |
| MPPT parpadeando / *blinking* | El ATtiny no comunica con el cargador / *ATtiny cannot reach the charger* |

## Firmware del ATtiny1616 / ATtiny1616 firmware

El BQ25798 desactiva su MPPT cada noche. El ATtiny1616 arranca con el sol, configura el cargador y vuelve a activarlo. Solo consume cuando hay panel. El firmware **compila, pero no se ha probado**.
*The BQ25798 disables its MPPT every night. The ATtiny1616 starts with the sun, configures the charger and enables it again. It only draws power when the panel is active. The firmware **compiles but is untested**.*

- [attiny1616_mppt.hex](firmware/attiny1616_mppt.hex): listo para grabar / *ready to flash*
- [attiny1616_mppt.c](firmware/attiny1616_mppt.c): código fuente / *source code*

Con un adaptador USB-serie en modo UPDI y [pymcuprog](https://pypi.org/project/pymcuprog/) (cambia `COM5` por tu puerto) / *With a USB-serial adapter wired for UPDI and pymcuprog (change `COM5` to your port)*:

```
pymcuprog write -t uart -u COM5 -d attiny1616 -f attiny1616_mppt.hex --erase --verify
```

## Cálculos sobre el cobre / Copper calculations

Caída de tensión calculada, no medida. / *Calculated voltage drop, not measured.*

| Camino / Path | Corriente / Current | Scout v2.1 | Scout 2.4G v2.1 |
| :--- | :---: | :---: | :---: |
| BQ25798 → BMS | 2,5 A | 21 mV | 22 mV |
| BQ25798 → interruptor / *switch* → TPS63020 | 2 A | 45 mV | 44 mV |
| TPS63020 → E22 | 1 A | 14 mV | - |
| TPS63020 → LoRa1121F33 | 1,4 A | - | 16 mV |
| TPS63020 → VG2392 | 1 A | - | 15 mV |
| TPS63020 → E28 | 0,8 A | 12 mV | 11 mV |

## Pendiente de verificar / Still to be verified

- **Todo el comportamiento real:** MPPT, temperaturas, ruido en la radio y arranque del TPS63020 con unos 1200 µF. / *All real-world behaviour: MPPT, temperatures, radio noise and TPS63020 start-up into about 1200 µF.*
- **Rotaciones del CPL.** / *CPL rotations.*
- **USB del Pro Micro:** si sigue cargando la batería y si despierta un BMS bloqueado. / *Pro Micro USB: whether it still charges the battery and wakes a tripped BMS.*
- **C1 (tántalo de 6,3 V):** a 5 V trabaja al 79 % de su tensión. Uno de 10 V da más margen. / *C1 (6.3 V tantalum) runs at 79% of its rating at 5 V. A 10 V part gives more margin.*
- **Zonas metálicas bajo el LoRa1121F33:** su hoja de datos no dice qué son y van sin conectar. / *Metal areas under the LoRa1121F33: its datasheet does not describe them, so they are left unconnected.*
- **VG2392S240X0M3:** pines tomados de la Scout 2.4G v1.3. / *Pinout taken from the Scout 2.4G v1.3.*
