<div align="center">

[🇪🇸 Español](README.md) · **🇬🇧 English**

# 🛰️ Albatastic Scout

**A solar Meshtastic node on a single board.**<br>
Two 18650 cells, an MPPT charger and the radio of your choice, in 53 × 89 mm.

![Status](https://img.shields.io/badge/v1.2-tested-3fb950)
![Meshtastic](https://img.shields.io/badge/Meshtastic-nRF52840-67ea94)

<img src="docs/hero.png" alt="Assembled Albatastic Scout: top side with the radio, the Pro Micro and the solar charger; bottom side with the two 18650 cells" width="100%">

### [🧩 Build it in 3D, step by step](https://sqtactical.github.io/mesh-configurator/?board=scout&lang=en)

Pick a radio and a charger, and get the shopping list and a guided build.

[Versions](#-which-version-should-i-order) · [Radios](#-choose-the-radio) · [Parts](#-bill-of-materials) · [Assembly](docs/assembly.md) · [Changes](#-changelog)

</div>

## ✨ What it offers

- ☀️ **Self-sufficient:** MPPT solar charger, two 18650 cells and battery protection (BMS) on the board itself.
- 📻 **Your choice of radio:** from 433 MHz to 2.4 GHz, up to 1 W.
- 🌡️ **Optional BME280** environmental sensor: temperature, humidity and pressure.
- 🔧 **Hand-solderable**, with modules that are easy to find.
- 🔌 **Main power switch** and an nRF52840 Pro Micro, soldered or socketed.

Made for simple nodes and quick deployments: camping, hiking, a balcony. It has no automatic hardware reset, so for a repeater somewhere hard to reach the [Albatastic PRO](https://github.com/EmilioAL-Git/PCB-Albatastic-PRO) is a better choice.

## 🔀 Which version should I order?

**If in doubt, v1.2**: it is the latest tested one.

| Version | Status | Choose it if… | Gerbers |
|---|---|---|---|
| ⭐ **v1.2** | ✅ Tested | You use an E22, E22P, E80 or E28 | [Download](Archivos%20v1.2/Scout_v1.2.zip) |
| **v1.2.1** | 🚧 Untested | You use an HT-RA62: it fixes its connection | [Download](Archivos%20v1.2/Scout_v1.2.1.zip) |
| **2.4G v1.3** | 🚧 Untested | You want 2.4 GHz with a LoRa1121F33 or VG2392 | [Download](Archivos%20v1.2/Scout_2.4_V1.3.zip) |

> [!NOTE]
> **Looking for the Scout v2.1?** It is a different design, with the charger, buck-boost, GPS and I2C built in, not manufactured yet. It has [its own page](Archivos%20v2.1/README.en.md); nothing below applies to it.

## 📻 Choose the radio

<img src="docs/radios.png" alt="The Scout with each radio: E22/E22P, HT-RA62, E80, E28, LoRa1121F33 and VG2392" width="100%">

Fit one. How it is powered depends on which one you choose:

| Radio | Band | Version | Power | Buy |
|---|---|---|---|---|
| **E22P** | 433 / 868 / 915 MHz | v1.x | Regulator at 5 V | [Link](https://es.aliexpress.com/item/1005010297548005.html) |
| **E22** | Sub-GHz, more bands, no filters | v1.x | Regulator at 5 V | [Link](https://es.aliexpress.com/item/1005009741346732.html) |
| **HT-RA62** | Sub-GHz | v1.2.1 | Pro Micro, no regulator | [Link](https://es.aliexpress.com/item/1005008363549136.html) |
| **E80** | Sub-GHz and 2.4 GHz | v1.x and 2.4G v1.3 | Pro Micro, no regulator | [Link](https://es.aliexpress.com/item/1005009119868850.html) |
| **E28** | 2.4 GHz | v1.2 and 2.4G v1.3 | Pro Micro (low power) or buck-boost at **3.3 V** | [Link](https://es.aliexpress.com/item/1005010288386483.html) |
| **LoRa1121F33-2G4** | Sub-GHz and 2.4 GHz | 2.4G v1.3 | Regulator at 5 V | [Link](https://www.nicerf.com/lora-module/lora-1121f33-2g4.html) |
| **VG2392S240X0M3** | 2.4 GHz | 2.4G v1.3 | Regulator at 5 V | [Link](https://www.lcsc.com/product-detail/C5359154.html) |

> [!CAUTION]
> **Never power the node without the antenna connected**: you can destroy the radio.

## 📦 Bill of materials

The [configurator](https://sqtactical.github.io/mesh-configurator/?board=scout&lang=en) lists only what your combination needs. This is everything. Links are not affiliate links.

<details>
<summary><b>Common parts</b></summary>
<br>

| Part | Qty | Buy | Notes |
|---|:---:|---|---|
| nRF52840 Pro Micro | 1 | [Link](https://es.aliexpress.com/item/1005007383375306.html) | With its pin headers |
| 1 × 18650 battery holder | 2 | [Link](https://es.aliexpress.com/item/4000692031094.html) | |
| 18650 cells | 2 | [Link](https://www.nkon.nl/) | New, good quality and the same model |
| 1S BMS | 1 | [Link](https://es.aliexpress.com/item/1005008217119006.html) | Battery protection |
| Switch | 1 | [Link](https://es.aliexpress.com/item/1005006143122311.html) | |
| 1206 resistors | 2 | [Link](https://es.aliexpress.com/item/1005002991902748.html) | 1 MΩ + 680 kΩ, or 2 × 1 MΩ. They measure the battery |
| Reset button | 1 | [Link](https://es.aliexpress.com/item/4001125532910.html) | |
| Tantalum capacitor, 100 µF, 6.3 V, case B | 1 | [Link](https://www.lcsc.com/product-detail/C688948.html) | C1, for 5 V radios. Polarized |
| BME280 | 1 | [Link](https://es.aliexpress.com/item/1005002963592665.html) | Optional |
| Antenna for your band | 1 | | Essential |

</details>

<details>
<summary><b>Solar charger: choose one</b></summary>
<br>

| Charger | Panel | Buy | Notes |
|---|---|---|---|
| **CN3795** | 9 to 18 V | [Link](https://es.aliexpress.com/item/1005009189097890.html) | Adjustable output |
| **CN3791** | 6, 9 or 12 V, depending on the version | [Link](https://es.aliexpress.com/item/1005008286456080.html) | Sellers often ship a random version: check it on arrival |
| **SD30CRMA** | 9, 12 or 18 V | [Link](https://es.aliexpress.com/item/1005007473789907.html) | Adjustable output |

</details>

<details>
<summary><b>Radio regulator: only if yours needs it</b></summary>
<br>

| Regulator | 5 V radios | E28 (3.3 V) | Buy |
|---|:---:|:---:|---|
| **5 V 3 A boost** | ✅ | ❌ | [Link](https://es.aliexpress.com/item/1005008051438437.html) |
| **HW-085 (MT3608)** | ✅ | ❌ | [Link](https://es.aliexpress.com/item/1005007013856492.html) |
| **Mini buck-boost** | ✅ | ✅ | [Link](https://es.aliexpress.com/item/1005011637436564.html) |
| **TPS63020** (v1.2 and later) | ✅ | ✅ | [Link](https://es.aliexpress.com/item/1005008099216597.html) |

</details>

> [!WARNING]
> **The TPS63020 is mounted upside down**, with its components facing the board. Its footprint has an error, and the right way up it is wired wrong.

## 🔩 Assembly

1. 🧩 **[Guided 3D build](https://sqtactical.github.io/mesh-configurator/?board=scout&lang=en)**, adapted to your parts.
2. 📖 **[Guide with photos](docs/assembly.md)**, to follow offline or print.

Built one? [Tell us in an issue](https://github.com/sqtactical/Albatastic-Scout/issues) with a photo and the version, especially if it is one of the untested ones.

## 📋 Changelog

<details>
<summary><b>See all versions</b></summary>
<br>

**🚧 2.4G v1.3 · untested**
- 2.4 GHz version: supports LoRa1121F33-2G4, VG2392S240X0M3, E28 and E80.

**🚧 v1.2.1 · untested**
- Fixed the HT-RA62 connection, which prevented using it.

**✅ v1.2 · tested**
- Added another 3.3 / 5 V buck-boost for the E22P and E28.
- Switch moved for better access.
- More legible silkscreen.

**🚧 v1.1 · untested**
- Fixed the CN3791 output, which was not connected.
- Fixed the E28, which was not connected to 3.3 V.
- Added a 3.3 / 5 V buck-boost option for the E22P and E28.
- Added the E28 power selector: Pro Micro (low power) or buck-boost (full power).

**✅ v1.0 · tested**
- First version: dual 18650 with BMS, E22/E22P, E80, E28 and HT-RA62, BME280, regulators and MPPT.

</details>

---

<sub>Provided without any warranty. Complying with your country's radio regulations (band, power and duty cycle) is your responsibility. The 3D images come from the configurator and use simplified models. Independent project, not affiliated with Meshtastic or the module manufacturers.</sub>
