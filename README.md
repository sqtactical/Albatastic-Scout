<div align="center">

**🇪🇸 Español** · [🇬🇧 English](README.en.md)

# 🛰️ Albatastic Scout

**Un nodo Meshtastic solar en una sola placa.**<br>
Dos 18650, cargador MPPT y la radio que tú elijas, en 53 × 89 mm.

![Estado](https://img.shields.io/badge/v1.2-testeada-3fb950)
![Meshtastic](https://img.shields.io/badge/Meshtastic-nRF52840-67ea94)

<img src="docs/hero.png" alt="Albatastic Scout montada: por arriba, con la radio, el Pro Micro y el cargador solar; por abajo, con las dos baterías 18650" width="100%">

### [🧩 Móntala en 3D, paso a paso](https://sqtactical.github.io/mesh-configurator/?board=scout)

Elige radio y cargador, y te da la lista de la compra y el montaje guiado.

[Versiones](#-qué-versión-pido) · [Radios](#-elige-la-radio) · [Materiales](#-lista-de-materiales) · [Montaje](docs/montaje.md) · [Cambios](#-historial-de-cambios)

</div>

## ✨ Qué tiene

- ☀️ **Autónoma:** cargador solar MPPT, dos baterías 18650 y protección (BMS) en la propia placa.
- 📻 **Radio a tu gusto:** de 433 MHz a 2,4 GHz, hasta 1 W.
- 🌡️ **Sensor ambiental** BME280 opcional: temperatura, humedad y presión.
- 🔧 **Se suelda a mano**, con módulos fáciles de encontrar.
- 🔌 **Interruptor general** y Pro Micro nRF52840, soldado o en zócalo.

Pensada para nodos sencillos y despliegues rápidos: acampadas, rutas, una terraza. No lleva reinicio automático por hardware, así que para un repetidor en un sitio de difícil acceso es mejor la [Albatastic PRO](https://github.com/EmilioAL-Git/PCB-Albatastic-PRO).

## 🔀 ¿Qué versión pido?

**Si dudas, la v1.2**: es la última testeada.

| Versión | Estado | Elígela si… | Gerbers |
|---|---|---|---|
| ⭐ **v1.2** | ✅ Testeada | Usas E22, E22P, E80 o E28 | [Descargar](Archivos%20v1.2/Scout_v1.2.zip) |
| **v1.2.1** | 🚧 Por testear | Usas HT-RA62: corrige su conexión | [Descargar](Archivos%20v1.2/Scout_v1.2.1.zip) |
| **2.4G v1.3** | 🚧 Por testear | Quieres 2,4 GHz con LoRa1121F33 o VG2392 | [Descargar](Archivos%20v1.2/Scout_2.4_V1.3.zip) |

> [!NOTE]
> **¿Buscas la Scout v2.1?** Es un diseño distinto, con el cargador, el buck-boost, el GPS y el I2C integrados, aún sin fabricar. Tiene [su propia página](Archivos%20v2.1/README.md); nada de lo que sigue vale para ella.

## 📻 Elige la radio

<img src="docs/radios.png" alt="La Scout con cada radio: E22/E22P, HT-RA62, E80, E28, LoRa1121F33 y VG2392" width="100%">

Se monta una. La alimentación depende de cuál elijas:

| Radio | Banda | Versión | Alimentación | Comprar |
|---|---|---|---|---|
| **E22P** | 433 / 868 / 915 MHz | v1.x | Regulador a 5 V | [Enlace](https://es.aliexpress.com/item/1005010297548005.html) |
| **E22** | Sub-GHz, más bandas, sin filtros | v1.x | Regulador a 5 V | [Enlace](https://es.aliexpress.com/item/1005009741346732.html) |
| **HT-RA62** | Sub-GHz | v1.2.1 | Pro Micro, sin regulador | [Enlace](https://es.aliexpress.com/item/1005008363549136.html) |
| **E80** | Sub-GHz y 2,4 GHz | v1.x y 2.4G v1.3 | Pro Micro, sin regulador | [Enlace](https://es.aliexpress.com/item/1005009119868850.html) |
| **E28** | 2,4 GHz | v1.2 y 2.4G v1.3 | Pro Micro (baja potencia) o buck-boost a **3,3 V** | [Enlace](https://es.aliexpress.com/item/1005010288386483.html) |
| **LoRa1121F33-2G4** | Sub-GHz y 2,4 GHz | 2.4G v1.3 | Regulador a 5 V | [Enlace](https://www.nicerf.com/lora-module/lora-1121f33-2g4.html) |
| **VG2392S240X0M3** | 2,4 GHz | 2.4G v1.3 | Regulador a 5 V | [Enlace](https://www.lcsc.com/product-detail/C5359154.html) |

> [!CAUTION]
> **No enciendas nunca el nodo sin la antena puesta**: puedes quemar la radio.

## 📦 Lista de materiales

El [configurador](https://sqtactical.github.io/mesh-configurator/?board=scout) te da sólo lo que necesita tu combinación. Aquí está todo. Los enlaces no son de afiliado.

<details>
<summary><b>Piezas comunes</b></summary>
<br>

| Pieza | Cant. | Comprar | Notas |
|---|:---:|---|---|
| Pro Micro nRF52840 | 1 | [Enlace](https://es.aliexpress.com/item/1005007383375306.html) | Con sus tiras de pines |
| Portapilas 1 × 18650 | 2 | [Enlace](https://es.aliexpress.com/item/4000692031094.html) | |
| Baterías 18650 | 2 | [Enlace](https://www.nkon.nl/es/) | Nuevas, de calidad y del mismo modelo |
| BMS 1S | 1 | [Enlace](https://es.aliexpress.com/item/1005008217119006.html) | Protección de la batería |
| Interruptor | 1 | [Enlace](https://es.aliexpress.com/item/1005006143122311.html) | |
| Resistencias 1206 | 2 | [Enlace](https://es.aliexpress.com/item/1005002991902748.html) | 1 MΩ + 680 kΩ, o 2 × 1 MΩ. Miden la batería |
| Pulsador de reset | 1 | [Enlace](https://es.aliexpress.com/item/4001125532910.html) | |
| Condensador de tántalo, 100 µF, 6,3 V, caja B | 1 | [Enlace](https://www.lcsc.com/product-detail/C688948.html) | C1, para las radios de 5 V. Tiene polaridad |
| BME280 | 1 | [Enlace](https://es.aliexpress.com/item/1005002963592665.html) | Opcional |
| Antena de tu banda | 1 | | Imprescindible |

</details>

<details>
<summary><b>Cargador solar: elige uno</b></summary>
<br>

| Cargador | Panel | Comprar | Notas |
|---|---|---|---|
| **CN3795** | 9 a 18 V | [Enlace](https://es.aliexpress.com/item/1005009189097890.html) | Salida ajustable |
| **CN3791** | 6, 9 o 12 V, según la versión | [Enlace](https://es.aliexpress.com/item/1005008286456080.html) | Suelen mandar una versión al azar: compruébala al recibirlo |
| **SD30CRMA** | 9, 12 o 18 V | [Enlace](https://es.aliexpress.com/item/1005007473789907.html) | Salida ajustable |

</details>

<details>
<summary><b>Regulador de la radio: sólo si la tuya lo necesita</b></summary>
<br>

| Regulador | Radios de 5 V | E28 (3,3 V) | Comprar |
|---|:---:|:---:|---|
| **Boost 5 V 3 A** | ✅ | ❌ | [Enlace](https://es.aliexpress.com/item/1005008051438437.html) |
| **HW-085 (MT3608)** | ✅ | ❌ | [Enlace](https://es.aliexpress.com/item/1005007013856492.html) |
| **Mini buck-boost** | ✅ | ✅ | [Enlace](https://es.aliexpress.com/item/1005011637436564.html) |
| **TPS63020** (v1.2 en adelante) | ✅ | ✅ | [Enlace](https://es.aliexpress.com/item/1005008099216597.html) |

</details>

> [!WARNING]
> **El TPS63020 se monta boca abajo**, con los componentes mirando a la placa. Su huella tiene un fallo y del derecho queda mal conectado.

## 🔩 Montaje

1. 🧩 **[Montaje guiado en 3D](https://sqtactical.github.io/mesh-configurator/?board=scout)**, adaptado a tus piezas.
2. 📖 **[Guía con fotos](docs/montaje.md)**, para seguirla sin conexión o imprimirla.

¿La has montado? [Cuéntalo en una incidencia](https://github.com/sqtactical/Albatastic-Scout/issues) con una foto y la versión, sobre todo si es una de las que están por testear.

## 📋 Historial de cambios

<details>
<summary><b>Ver todas las versiones</b></summary>
<br>

**🚧 2.4G v1.3 · por testear**
- Versión para 2,4 GHz: admite LoRa1121F33-2G4, VG2392S240X0M3, E28 y E80.

**🚧 v1.2.1 · por testear**
- Corregida la conexión del HT-RA62, que impedía usarlo.

**✅ v1.2 · testeada**
- Añadido un buck-boost más, de 3,3 / 5 V, para E22P y E28.
- Interruptor recolocado para que sea más accesible.
- Serigrafía más legible.

**🚧 v1.1 · por testear**
- Corregida la salida del CN3791, que no estaba conectada.
- Corregido el E28, que no estaba conectado a 3,3 V.
- Añadida la opción de buck-boost de 3,3 / 5 V para E22P y E28.
- Añadido el selector de alimentación del E28: Pro Micro (baja potencia) o buck-boost (potencia máxima).

**✅ v1.0 · testeada**
- Primera versión: doble 18650 con BMS, E22/E22P, E80, E28 y HT-RA62, BME280, reguladores y MPPT.

</details>

---

<sub>Se ofrece sin ninguna garantía. Cumplir la normativa de radio de tu país (banda, potencia y ciclo de trabajo) es responsabilidad tuya. Las imágenes 3D son del configurador y usan modelos simplificados. Proyecto independiente, sin relación con Meshtastic ni con los fabricantes de los módulos.</sub>
