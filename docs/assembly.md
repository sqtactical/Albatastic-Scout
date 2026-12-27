[← Back](../README.en.md) · [🇪🇸 Español](montaje.md) · **🇬🇧 English**

# 🔩 Building the Scout v1.x

For the v1.x boards and the 2.4G v1.3. The v2.1 has [its own guide](../Archivos%20v2.1/README.en.md). Prefer to see it in 3D with your parts? Use the [guided build](https://sqtactical.github.io/mesh-configurator/?board=scout&lang=en).

> [!CAUTION]
> Before inserting the batteries or connecting the panel, check with a multimeter (continuity) that there are no shorts between VCC, 3.3V, 5V and GND.

Build from the lowest parts to the tallest.

## 1. Resistors, reset and C1

1. Solder the two 1206 divider resistors: R1 = 1 MΩ and R2 = 680 kΩ (or 1 MΩ for both).
2. Solder the reset button.
3. If your radio runs at 5 V, solder C1. **It is a tantalum capacitor: the stripe marks the positive side**, which goes to the 5 V pad. Reversed, it can blow up.

<p align="center"><img width="450" alt="Resistors and reset button" src="https://github.com/user-attachments/assets/a9409473-f548-42eb-82bb-4ad1ca9701d4"></p>

## 2. Pro Micro

1. Insert the pin headers into the PCB long side first, with the board on a flat table so the pins don't sink. Place the Pro Micro on top, without soldering it, to keep them aligned.

<p align="center"><img width="450" alt="Headers in place with the Pro Micro on top" src="https://github.com/user-attachments/assets/040c51aa-8b79-4a94-864d-5560db9f15ed"></p>

2. Solder one pin on each side from the top, remove the Pro Micro and solder the rest to the board. The bottom side must stay flat: the battery holders go there.
3. Remove the black plastic spacer with tweezers or pliers, without scratching the PCB.

<p align="center"><img width="450" alt="Headers without the plastic spacer" src="https://github.com/user-attachments/assets/c86b3496-590d-4df6-988b-60bc62861795"></p>

4. Push the Pro Micro all the way down, with the USB-C towards the board edge. Solder it and trim the excess pin length.

<p align="center"><img width="450" alt="Soldered Pro Micro" src="https://github.com/user-attachments/assets/abfaf76c-c716-4578-8789-00339532d341"></p>

> [!TIP]
> **Want it removable?** Instead of point 4, fit female headers over the soldered pins, push them all the way down and solder the Pro Micro on top of them. Don't trim the male pins.

<p align="center"><img width="450" alt="Socketed Pro Micro" src="https://github.com/user-attachments/assets/c834e84b-9a76-411f-a737-599288a12b1c"></p>

## 3. Regulator and jumpers

If your regulator is adjustable, **measure its output before soldering the radio**.

| Radio | Regulator | Jumpers |
|---|---|---|
| E22, E22P, LoRa1121F33, VG2392 | Boost or HW-085 | None |
| E22, E22P, LoRa1121F33, VG2392 | Mini buck-boost or TPS63020, at **5 V** | Close JP2 ("Buck-boost = 5V") |
| E28, full power | Mini buck-boost or TPS63020, at **3.3 V** | E28 selector on "Buck-Boost". **Don't close JP2** |
| E28, low power | None | E28 selector on "ProMicro" |
| E80, HT-RA62 | None | None |

> [!WARNING]
> **The TPS63020 goes upside down**, with its components facing the board and the flat side on top. Its footprint has an error, and the right way up it is wired wrong. Solder the corner pads along the edge.

## 4. Radio

1. Solder the module you chose, checking its orientation first.
2. With an E22 or E22P on the v1.x boards, bridge the selector for your model:

| Model | Join the centre pad to |
|---|---|
| E22-400, E22P-433, E22-900 | The upper one |
| E22P-868, E22-170 | The lower one |

> [!CAUTION]
> **Never power the node without the antenna connected**: you can destroy the radio.

## 5. BME280 and switch

1. Solder the BME280 by its four pins, if you use it.
2. Trim the switch legs slightly and insert it until they are flush on the battery side. Solder it: it must sit flat.

<p align="center"><img width="450" alt="Switch and BME280" src="https://github.com/user-attachments/assets/92099a40-0d97-4dfa-82c5-f6a467fbbd49"></p>

## 6. Solar charger

Solder the module in its position, checking the VIN and BAT polarity first.

> [!WARNING]
> With the **CN3791**, compare your module's pins with the ones on the board: there are several versions.

## 7. BMS and batteries

1. Solder the BMS on the bottom side, respecting B+ and B−. **Trick:** put a 2 to 3 mm blob of solder on two of its pads, flip it over with tweezers and heat from the board to join them.
2. Repeat the short-circuit check from the beginning.
3. Solder the battery holders and insert the cells, respecting the polarity.

## 8. First power-on

1. Connect the antenna.
2. Connect the panel or a USB-C cable to the Pro Micro: the BMS needs to receive power the first time to activate.
3. Turn on the switch.
