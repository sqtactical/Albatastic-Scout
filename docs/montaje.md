[← Volver](../README.md) · **🇪🇸 Español** · [🇬🇧 English](assembly.md)

# 🔩 Montaje de la Scout v1.x

Válida para las v1.x y la 2.4G v1.3. La v2.1 tiene [su propia guía](../Archivos%20v2.1/README.md). ¿Prefieres verlo en 3D con tus piezas? Usa el [montaje guiado](https://sqtactical.github.io/mesh-configurator/?board=scout).

> [!CAUTION]
> Antes de poner las baterías o conectar el panel, comprueba con el multímetro (continuidad) que no hay cortos entre VCC, 3.3V, 5V y GND.

Se monta de lo más bajo a lo más alto.

## 1. Resistencias, reset y C1

1. Suelda las dos resistencias 1206 del divisor: R1 = 1 MΩ y R2 = 680 kΩ (o 1 MΩ las dos).
2. Suelda el pulsador de reset.
3. Si tu radio va a 5 V, suelda C1. **Es de tántalo: la banda marca el positivo**, que va al pad de 5 V. Al revés puede reventar.

<p align="center"><img width="450" alt="Resistencias y pulsador de reset" src="https://github.com/user-attachments/assets/a9409473-f548-42eb-82bb-4ad1ca9701d4"></p>

## 2. Pro Micro

1. Mete las tiras de pines en la PCB por el lado largo, con la placa sobre una mesa plana para que los pines no se hundan. Pon el Pro Micro encima, sin soldarlo, para que queden alineadas.

<p align="center"><img width="450" alt="Pines colocados con el Pro Micro encima" src="https://github.com/user-attachments/assets/040c51aa-8b79-4a94-864d-5560db9f15ed"></p>

2. Suelda por arriba un pin de cada lado, retira el Pro Micro y suelda el resto a la placa. La cara de abajo tiene que quedar plana: ahí van los portapilas.
3. Quita el separador de plástico negro con pinzas o alicates, sin rayar la PCB.

<p align="center"><img width="450" alt="Pines sin el separador de plástico" src="https://github.com/user-attachments/assets/c86b3496-590d-4df6-988b-60bc62861795"></p>

4. Empuja el Pro Micro hasta el fondo, con el USB-C hacia el borde de la placa. Suéldalo y corta lo que sobre de los pines.

<p align="center"><img width="450" alt="Pro Micro soldado" src="https://github.com/user-attachments/assets/abfaf76c-c716-4578-8789-00339532d341"></p>

> [!TIP]
> **¿Lo quieres desmontable?** En vez del punto 4, encaja tiras hembra sobre los pines ya soldados, empújalas hasta el fondo y suelda el Pro Micro encima de ellas. No cortes los pines macho.

<p align="center"><img width="450" alt="Pro Micro en zócalo" src="https://github.com/user-attachments/assets/c834e84b-9a76-411f-a737-599288a12b1c"></p>

## 3. Regulador y puentes

Si tu regulador es ajustable, **mide su salida antes de soldar la radio**.

| Radio | Regulador | Puentes |
|---|---|---|
| E22, E22P, LoRa1121F33, VG2392 | Boost o HW-085 | Ninguno |
| E22, E22P, LoRa1121F33, VG2392 | Mini buck-boost o TPS63020, a **5 V** | Cierra JP2 («Buck-boost = 5V») |
| E28, potencia máxima | Mini buck-boost o TPS63020, a **3,3 V** | Selector del E28 en «Buck-Boost». **No cierres JP2** |
| E28, baja potencia | Ninguno | Selector del E28 en «ProMicro» |
| E80, HT-RA62 | Ninguno | Ninguno |

> [!WARNING]
> **El TPS63020 va boca abajo**, con los componentes mirando a la placa y la cara lisa hacia arriba. Su huella tiene un fallo y del derecho queda mal conectado. Suelda los pads de las esquinas por el borde.

## 4. Radio

1. Suelda el módulo que hayas elegido, comprobando antes la orientación.
2. Con E22 o E22P en las v1.x, puentea el selector según tu modelo:

| Modelo | Une el pad central con |
|---|---|
| E22-400, E22P-433, E22-900 | El superior |
| E22P-868, E22-170 | El inferior |

> [!CAUTION]
> **No enciendas nunca el nodo sin la antena puesta**: puedes quemar la radio.

## 5. BME280 e interruptor

1. Suelda el BME280 en sus cuatro pines, si lo usas.
2. Recorta un poco las patas del interruptor y mételo hasta que queden a ras por la cara de las baterías. Suéldalo: tiene que quedar plano.

<p align="center"><img width="450" alt="Interruptor y BME280" src="https://github.com/user-attachments/assets/92099a40-0d97-4dfa-82c5-f6a467fbbd49"></p>

## 6. Cargador solar

Suelda el módulo en su posición, comprobando antes la polaridad de VIN y BAT.

> [!WARNING]
> Con el **CN3791**, compara los pines de tu módulo con los de la placa: hay varias versiones.

## 7. BMS y baterías

1. Suelda el BMS por la cara de abajo, respetando B+ y B−. **Truco:** pon una gota de estaño de 2 o 3 mm en dos de sus pads, dale la vuelta con unas pinzas y calienta desde la placa para unirlos.
2. Repite la comprobación de cortos del principio.
3. Suelda los portapilas y pon las baterías, respetando la polaridad.

## 8. Primer encendido

1. Conecta la antena.
2. Conecta el panel o un cable USB-C al Pro Micro: el BMS necesita recibir corriente la primera vez para activarse.
3. Enciende el interruptor.
