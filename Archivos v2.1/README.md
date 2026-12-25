# 🛰️ Albatastic Scout v2.1

> ⚠️ **Diseño sin fabricar ni probar.** Ha pasado las comprobaciones de diseño (ERC, DRC y paridad esquema-placa), pero nadie ha montado todavía una placa. Pide pocas unidades y prueba primero la alimentación sin la radio puesta.
>
> ⚠️ **Not manufactured or tested yet.** The design passes ERC, DRC and schematic parity, but no board has been built. Order a small batch and test the power section before fitting the radio.

| | [Scout v2.1](Scout_v2.1) | [Scout 2.4G v2.1](Scout_2.4G_v2.1) |
| :--- | :---: | :---: |
| **Radios** (se monta una / fit one) | E22 / E22P, E80, E28, HT-RA62 | LoRa1121F33-2G4, VG2392S240X0M3, E28, E80 |
| **Gerbers** | [Scout_v2.1.zip](Scout_v2.1/Scout_v2.1.zip) | [Scout_2.4G_v2.1.zip](Scout_2.4G_v2.1/Scout_2.4G_v2.1.zip) |
| **Vista / Preview** | <img src="Scout_v2.1/placa_arriba.png" width="300"> | <img src="Scout_2.4G_v2.1/placa_arriba.png" width="300"> |

📄 [Documentación técnica / Technical documentation](DOCUMENTACION.md) · 💾 [Firmware ATtiny1616](firmware)

---

## 🇪🇸 Castellano

### Novedades
- **Cargador solar MPPT integrado** (BQ25798) para paneles de 12 y 18 V. Sustituye al módulo externo.
- **Buck-boost integrado** (TPS63020) para la radio: 3,3 V de fábrica, 5 V cerrando JP1. Está en el extremo opuesto a la radio.
- **Condensadores junto a la radio:** electrolítico de 1000 µF, tántalo de 100 µF y cerámicos.
- **Conector GPS** de 5 pines con alimentación conmutada y **dos conectores I2C** (Qwiic y tira de 4 pines).
- **El panel carga aunque el interruptor esté en OFF.**
- Mismo tamaño que la v1.2: 52,73 × 88,60 mm. Ahora con **4 capas**.

### Archivos de cada versión
| Archivo | Contenido |
| :--- | :--- |
| `Scout_*.zip` | Gerbers y taladros |
| `BOM.csv` y `CPL.csv` | Montaje SMD, todo en la cara superior, con referencias LCSC |
| `BOM_montaje_a_mano.csv` | Módulos, portapilas, interruptor y tiras de pines |
| `esquema.pdf` | Esquema |
| `placa_arriba.png`, `placa_abajo.png` | Vistas de la placa |

### Cómo pedirla
1. Sube el `.zip` de gerbers. Elige **4 capas** y 1,6 mm.
2. Para el montaje SMD, sube `BOM.csv` y `CPL.csv`.
3. **Revisa las rotaciones en la vista previa.** No están comprobadas, sobre todo las de U1, U2, U3, D1, D2, D3, C1, C2, Q1, Q2, J1 y J3.

### JP1: tensión de la radio
| Radio | JP1 |
| :--- | :--- |
| E22 / E22P | Cerrado (5 V) |
| LoRa1121F33-2G4, VG2392S240X0M3 | Cerrado (5 V) |
| **E28** | **Abierto (3,3 V). A 5 V se quema** |
| E80, HT-RA62 | Indiferente: usan los 3,3 V del Pro Micro |

### Montaje
1. Graba el ATtiny1616 (ver [documentación](DOCUMENTACION.md#firmware-del-attiny1616--attiny1616-firmware)). Sin su firmware la placa carga, pero sin MPPT.
2. Suelda interruptor, BMS y portapilas. Respeta la polaridad marcada en la cara inferior.
3. **Sin la radio montada**, coloca las baterías, enciende y mide la salida en el pad `3.3/5V`: unos 3,3 V con JP1 abierto o unos 4,9 V con JP1 cerrado. Si no hay tensión, el BMS puede estar dormido: conecta el panel para activarlo.
4. Con el panel conectado, comprueba que carga.
5. Suelda el Pro Micro y la radio. En la v2.1, si usas E22 o E22P, puentea el selector según el modelo rotulado en la placa.
6. **Comprueba el pin 1 de la radio.** El LoRa1121F33 y el E28 también encajan girados 180°.
7. Conecta siempre la antena antes de encender.

### Límites
- **Panel:** la tensión en vacío no debe pasar de **24 V**, tampoco con frío. Un panel de «18 V» suele dar unos 22 V.
- **Baterías:** dos 18650 en paralelo, siempre con BMS 1S. Iguálalas a la misma tensión antes de montarlas.

---

## 🇬🇧 English

### What's new
- **Built-in MPPT solar charger** (BQ25798) for 12 V and 18 V panels. It replaces the external module.
- **Built-in buck-boost** (TPS63020) for the radio: 3.3 V by default, 5 V with JP1 closed. It sits at the opposite end from the radio.
- **Capacitors next to the radio:** 1000 µF electrolytic, 100 µF tantalum and ceramics.
- **5-pin GPS header** with switched power, and **two I2C connectors** (Qwiic and a 4-pin header).
- **The panel charges the batteries even with the switch OFF.**
- Same size as v1.2: 52.73 × 88.60 mm. Now **4 layers**.

### Files in each version
| File | Contents |
| :--- | :--- |
| `Scout_*.zip` | Gerbers and drill files |
| `BOM.csv` and `CPL.csv` | SMD assembly, top side only, with LCSC part numbers |
| `BOM_montaje_a_mano.csv` | Hand-soldered parts: modules, battery holders, switch and pin headers |
| `esquema.pdf` | Schematic |
| `placa_arriba.png`, `placa_abajo.png` | Top and bottom views |

### Ordering
1. Upload the gerber `.zip`. Choose **4 layers**, 1.6 mm.
2. For SMD assembly, upload `BOM.csv` and `CPL.csv`.
3. **Check part rotations in the preview.** They are unverified, especially U1, U2, U3, D1, D2, D3, C1, C2, Q1, Q2, J1 and J3.

### JP1: radio voltage
| Radio | JP1 |
| :--- | :--- |
| E22 / E22P | Closed (5 V) |
| LoRa1121F33-2G4, VG2392S240X0M3 | Closed (5 V) |
| **E28** | **Open (3.3 V). 5 V will destroy it** |
| E80, HT-RA62 | Either: they use the Pro Micro 3.3 V rail |

### Assembly
1. Flash the ATtiny1616 (see the [documentation](DOCUMENTACION.md#firmware-del-attiny1616--attiny1616-firmware)). Without its firmware the board charges, but without MPPT.
2. Solder the switch, BMS and battery holders. Follow the polarity marked on the bottom side.
3. **With no radio fitted**, insert the batteries, switch on and measure the `3.3/5V` pad: about 3.3 V with JP1 open, or about 4.9 V with JP1 closed. If there is no voltage, the BMS may be asleep: connect the panel to wake it up.
4. With the panel connected, check that it charges.
5. Solder the Pro Micro and the radio. On the v2.1, if you use an E22 or E22P, bridge the selector for the model printed on the board.
6. **Check the radio's pin 1.** The LoRa1121F33 and the E28 also fit when rotated 180°.
7. Always connect the antenna before powering on.

### Limits
- **Panel:** open-circuit voltage must stay below **24 V**, even in cold weather. An "18 V" panel usually gives about 22 V.
- **Batteries:** two 18650 cells in parallel, always with a 1S BMS. Bring both to the same voltage before fitting them.
