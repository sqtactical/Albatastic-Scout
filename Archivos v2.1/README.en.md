<div align="center">

[🇪🇸 Español](README.md) · **🇬🇧 English**

# 🛰️ Albatastic Scout v2.1

**The Scout with everything built in.**<br>
Solar charger, buck-boost, GPS and I2C on the board itself, in the same 53 × 89 mm.

![Status](https://img.shields.io/badge/status-not%20manufactured%20or%20tested-orange)
![Layers](https://img.shields.io/badge/PCB-4%20layers-4c8eda)
![Meshtastic](https://img.shields.io/badge/Meshtastic-nRF52840-67ea94)

<img src="docs/hero.png" alt="Scout v2.1 from the top and the bottom, and Scout 2.4G v2.1 from the top" width="100%">

[Versions](#-choose-your-version) · [Ordering](#-ordering) · [Parts](#-what-you-solder) · [JP1](#-jp1-radio-voltage) · [Assembly](#-assembly) · [Limits](#-limits) · [Technical documentation](DOCUMENTACION.md)

</div>

> [!WARNING]
> **Nobody has manufactured or tested this board yet.** It passes the design checks (ERC, DRC and schematic parity). If you order it, start with a few and test the power section before fitting the radio.
>
> Looking for something already tested? Use the [Scout v1.2](../README.en.md).

## 🆚 What changes from v1.x

It is a different design: **neither the parts nor the assembly of v1.x apply to this one.**

| | v1.x | v2.1 |
|---|---|---|
| **Solar charger** | External module of your choice | Built in: BQ25798 with MPPT, up to 2 A |
| **Radio power** | External module of your choice | Built in: TPS63020, 3.3 or 5 V with a jumper |
| **GPS** | No | 5-pin header with switched power |
| **I2C** | BME280 only | Also a Qwiic connector and a 4-pin header |
| **Charges with the switch OFF** | No | Yes |
| **PCB** | 2 layers | 4 layers |
| **Assembly** | All by hand | SMD from the factory; modules and connectors by hand |

## 🔀 Choose your version

Only the radios differ. Fit one.

| | [**Scout v2.1**](Scout_v2.1) | [**Scout 2.4G v2.1**](Scout_2.4G_v2.1) |
|---|---|---|
| **Radios** | E22 / E22P, E80, E28, HT-RA62 | LoRa1121F33-2G4, VG2392S240X0M3, E28, E80 |
| **Gerbers** | [Download](Scout_v2.1/Scout_v2.1.zip) | [Download](Scout_2.4G_v2.1/Scout_2.4G_v2.1.zip) |
| **Schematic** | [PDF](Scout_v2.1/esquema.pdf) | [PDF](Scout_2.4G_v2.1/esquema.pdf) |
| **BOM and placement** | [BOM](Scout_v2.1/BOM.csv) · [CPL](Scout_v2.1/CPL.csv) | [BOM](Scout_2.4G_v2.1/BOM.csv) · [CPL](Scout_2.4G_v2.1/CPL.csv) |

## 🏭 Ordering

1. Upload the Gerber `.zip`. Choose **4 layers** and 1.6 mm.
2. For SMD assembly, upload `BOM.csv` and `CPL.csv`. Everything goes on the top side and has LCSC part numbers.
3. **Check the rotations in the preview.** They are unverified, especially U1, U2, U3, D1, D2, D3, C1, C2, Q1, Q2, J1 and J3.

## 📦 What you solder

| Part | Ref. | Qty |
|---|---|:---:|
| nRF52840 Pro Micro | U5 | 1 |
| Radio of your choice | U4, U6, U7, U9 or U22 | 1 |
| 1S BMS | U19 | 1 |
| BH-18650 battery holder | BT1, BT2 | 2 |
| SS12D10G5 switch | SW2 | 1 |
| 4 × 3 mm reset button | SW1 | 1 |
| BME280 (optional) | U20 | 1 |
| 5-pin header for the GPS (optional) | J2 | 1 |
| 4-pin header for I2C (optional) | J4 | 1 |

You also need two 18650 cells and an antenna for your band. The list is in `BOM_montaje_a_mano.csv`: [v2.1](Scout_v2.1/BOM_montaje_a_mano.csv) · [2.4G v2.1](Scout_2.4G_v2.1/BOM_montaje_a_mano.csv).

## ⚡ JP1: radio voltage

| Radio | JP1 |
|---|---|
| E22 / E22P | Closed (5 V) |
| LoRa1121F33-2G4, VG2392S240X0M3 | Closed (5 V) |
| **E28** | **Open (3.3 V)** |
| E80, HT-RA62 | Either: they use the Pro Micro's 3.3 V |

> [!CAUTION]
> **With the E28, leave JP1 open. 5 V will destroy it.**

## 🔩 Assembly

1. **Flash the ATtiny1616** ([how to](DOCUMENTACION.md#firmware-del-attiny1616--attiny1616-firmware)). Without its firmware the board charges, but without MPPT.
2. **Solder the switch, the BMS and the battery holders.** Follow the polarity marked on the bottom side.
3. **Test the power section without the radio.** Insert the batteries, switch on and measure the `3.3/5V` pad: about 3.3 V with JP1 open, or about 4.9 V with JP1 closed. If there is no voltage, the BMS may be asleep: connect the panel to wake it up.
4. **Connect the panel** and check that it charges.
5. **Solder the Pro Micro and the radio.** On the v2.1 with an E22 or E22P, bridge the selector for the model printed on the board.
6. **Connect the antenna** before powering on.

> [!WARNING]
> **Check the radio's pin 1.** The LoRa1121F33 and the E28 also fit when rotated 180°.

## 🚫 Limits

- **12 or 18 V panel, and never more than 24 V open-circuit**, even in cold weather. An "18 V" panel usually gives about 22 V.
- **Two 18650 cells in parallel, always with a 1S BMS.** Bring both to the same voltage before fitting them.

## 🚧 Status

- [x] Design and manufacturing files for both versions
- [x] The ATtiny1616 firmware compiles
- [ ] Manufacture and test the first board
- [ ] Verify the assembly rotations
- [ ] Measure MPPT, temperatures and radio noise

Pinouts, LEDs, calculations and everything still pending are in the [technical documentation](DOCUMENTACION.md).

Building one? [Tell us in an issue](https://github.com/sqtactical/Albatastic-Scout/issues), whether it works or not.

---

<sub>Provided without any warranty. Complying with your country's radio regulations (band, power and duty cycle) is your responsibility. Independent project, not affiliated with Meshtastic or the module manufacturers.</sub>
