<div align="center">

**🇪🇸 Español** · [🇬🇧 English](README.en.md)

# 🛰️ Albatastic Scout v2.1

**La Scout con todo integrado.**<br>
Cargador solar, buck-boost, GPS e I2C en la propia placa, en los mismos 53 × 89 mm.

![Estado](https://img.shields.io/badge/estado-sin%20fabricar%20ni%20probar-orange)
![Capas](https://img.shields.io/badge/PCB-4%20capas-4c8eda)
![Meshtastic](https://img.shields.io/badge/Meshtastic-nRF52840-67ea94)

<img src="docs/hero.png" alt="Scout v2.1 por arriba y por abajo, y Scout 2.4G v2.1 por arriba" width="100%">

[Versiones](#-elige-tu-versión) · [Fabricarla](#-fabricarla) · [Materiales](#-lo-que-sueldas-tú) · [JP1](#-jp1-la-tensión-de-la-radio) · [Montaje](#-montaje) · [Límites](#-límites) · [Documentación técnica](DOCUMENTACION.md)

</div>

> [!WARNING]
> **Nadie ha fabricado ni probado todavía esta placa.** Pasa las comprobaciones de diseño (ERC, DRC y paridad esquema-placa). Si la pides, empieza por pocas y prueba la alimentación sin la radio puesta.
>
> ¿Buscas algo ya testeado? Usa la [Scout v1.2](../README.md).

## 🆚 Qué cambia respecto a la v1.x

Es un diseño distinto: **ni los materiales ni el montaje de la v1.x sirven para esta.**

| | v1.x | v2.1 |
|---|---|---|
| **Cargador solar** | Módulo externo a elegir | Integrado: BQ25798 con MPPT, hasta 2 A |
| **Alimentación de la radio** | Módulo externo a elegir | Integrada: TPS63020, 3,3 o 5 V con un puente |
| **GPS** | No | Conector de 5 pines con alimentación conmutada |
| **I2C** | Sólo el BME280 | Además, conector Qwiic y tira de 4 pines |
| **Carga con el interruptor en OFF** | No | Sí |
| **PCB** | 2 capas | 4 capas |
| **Montaje** | Todo a mano | SMD de fábrica; módulos y conectores a mano |

## 🔀 Elige tu versión

Sólo cambian las radios. Se monta una.

| | [**Scout v2.1**](Scout_v2.1) | [**Scout 2.4G v2.1**](Scout_2.4G_v2.1) |
|---|---|---|
| **Radios** | E22 / E22P, E80, E28, HT-RA62 | LoRa1121F33-2G4, VG2392S240X0M3, E28, E80 |
| **Gerbers** | [Descargar](Scout_v2.1/Scout_v2.1.zip) | [Descargar](Scout_2.4G_v2.1/Scout_2.4G_v2.1.zip) |
| **Esquema** | [PDF](Scout_v2.1/esquema.pdf) | [PDF](Scout_2.4G_v2.1/esquema.pdf) |
| **BOM y posiciones** | [BOM](Scout_v2.1/BOM.csv) · [CPL](Scout_v2.1/CPL.csv) | [BOM](Scout_2.4G_v2.1/BOM.csv) · [CPL](Scout_2.4G_v2.1/CPL.csv) |

## 🏭 Fabricarla

1. Sube el `.zip` de Gerbers. Elige **4 capas** y 1,6 mm.
2. Para el montaje SMD, sube `BOM.csv` y `CPL.csv`. Va todo por la cara de arriba y lleva las referencias de LCSC.
3. **Revisa las rotaciones en la vista previa.** No están comprobadas, sobre todo las de U1, U2, U3, D1, D2, D3, C1, C2, Q1, Q2, J1 y J3.

## 📦 Lo que sueldas tú

| Pieza | Ref. | Cant. |
|---|---|:---:|
| Pro Micro nRF52840 | U5 | 1 |
| Radio, la que elijas | U4, U6, U7, U9 o U22 | 1 |
| BMS 1S | U19 | 1 |
| Portapilas BH-18650 | BT1, BT2 | 2 |
| Interruptor SS12D10G5 | SW2 | 1 |
| Pulsador de reset 4 × 3 mm | SW1 | 1 |
| BME280 (opcional) | U20 | 1 |
| Tira de 5 pines para el GPS (opcional) | J2 | 1 |
| Tira de 4 pines para I2C (opcional) | J4 | 1 |

También necesitas dos baterías 18650 y la antena de tu banda. La lista está en `BOM_montaje_a_mano.csv`: [v2.1](Scout_v2.1/BOM_montaje_a_mano.csv) · [2.4G v2.1](Scout_2.4G_v2.1/BOM_montaje_a_mano.csv).

## ⚡ JP1: la tensión de la radio

| Radio | JP1 |
|---|---|
| E22 / E22P | Cerrado (5 V) |
| LoRa1121F33-2G4, VG2392S240X0M3 | Cerrado (5 V) |
| **E28** | **Abierto (3,3 V)** |
| E80, HT-RA62 | Indiferente: usan los 3,3 V del Pro Micro |

> [!CAUTION]
> **Con el E28, deja JP1 abierto. A 5 V se quema.**

## 🔩 Montaje

1. **Graba el ATtiny1616** ([cómo hacerlo](DOCUMENTACION.md#firmware-del-attiny1616--attiny1616-firmware)). Sin su firmware la placa carga, pero sin MPPT.
2. **Suelda el interruptor, el BMS y los portapilas.** Respeta la polaridad marcada en la cara de abajo.
3. **Prueba la alimentación sin la radio.** Pon las baterías, enciende y mide en el pad `3.3/5V`: unos 3,3 V con JP1 abierto o unos 4,9 V con JP1 cerrado. Si no hay tensión, el BMS puede estar dormido: conecta el panel para activarlo.
4. **Conecta el panel** y comprueba que carga.
5. **Suelda el Pro Micro y la radio.** En la v2.1 con E22 o E22P, puentea el selector según el modelo rotulado en la placa.
6. **Conecta la antena** antes de encender.

> [!WARNING]
> **Comprueba el pin 1 de la radio.** El LoRa1121F33 y el E28 también encajan girados 180°.

## 🚫 Límites

- **Panel de 12 o 18 V, y nunca más de 24 V en vacío**, tampoco con frío. Un panel de «18 V» suele dar unos 22 V.
- **Dos 18650 en paralelo, siempre con BMS 1S.** Iguálalas a la misma tensión antes de montarlas.

## 🚧 Estado

- [x] Diseño y ficheros de fabricación de las dos versiones
- [x] El firmware del ATtiny1616 compila
- [ ] Fabricar y probar la primera placa
- [ ] Comprobar las rotaciones del montaje
- [ ] Medir el MPPT, las temperaturas y el ruido en la radio

Los pines, los LED, los cálculos y todo lo pendiente están en la [documentación técnica](DOCUMENTACION.md).

¿Montas una? [Cuéntalo en una incidencia](https://github.com/sqtactical/Albatastic-Scout/issues), funcione o no.

---

<sub>Se ofrece sin ninguna garantía. Cumplir la normativa de radio de tu país (banda, potencia y ciclo de trabajo) es responsabilidad tuya. Proyecto independiente, sin relación con Meshtastic ni con los fabricantes de los módulos.</sub>
