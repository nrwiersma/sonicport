<picture>
  <source media="(prefers-color-scheme: dark)" srcset="http://svg.wiersma.co.za/github/project.v2?title=sonicport&tag=smart%20poe%20amplifier&mode=dark">
  <source media="(prefers-color-scheme: light)" srcset="http://svg.wiersma.co.za/github/project.v2?title=sonicport&tag=smart%20poe%20amplifier">
  <img alt="Logo" src="http://svg.wiersma.co.za/github/project.v2?title=sonicport&tag=smart%20poe%20amplifier">
</picture>

[![GitHub release](https://img.shields.io/github/release/nrwiersma/sonicport.svg)](https://github.com/nrwiersma/sonicport/releases)
[![GitHub license](https://img.shields.io/badge/license-MIT-blue.svg)](https://raw.githubusercontent.com/nrwiersma/sonicport/main/LICENCE)

`SonicPort` is a smart amplifier powered entirely over Power over Ethernet (PoE). A single network cable provides both 
power and audio, which makes it easy to add speakers to rooms where running mains power is inconvenient. It can be 
controlled and integrated into home automation using ESPHome.

![board image](assets/assembled.png)

## Key Features

* Powered by 802.3af/at PoE, with an optional DC barrel jack or USB-C input
* Class-D stereo amplification using the TAS5805M with built-in DSP
* Wired Ethernet connectivity using the W5500
* ESP32-S3 for audio streaming and control
* Native Home Assistant integration through ESPHome

## Firmware

ESPHome firmware is available for the device. See the releases for the latest version. The firmware can be flashed 
using the [ESPHome Web installer](https://web.esphome.io).

## Hardware

The hardware is based on the ESP32-S3 module, the W5500 Ethernet controller and the TAS5805M digital input Class-D 
amplifier. Power is taken from the Ethernet cable by a PoE module, and is regulated to supply the amplifier and the 
rest of the board. When more than one power source is connected, the power multiplexers select between them 
automatically.

See the [Schematic](Schematic.pdf) for more details on the hardware design.

### BOM

See the [Interactive BOM](https://htmlpreview.github.io/?https://github.com/nrwiersma/sonicport/blob/main/bom/ibom.html) [(provided by InteractiveHtmlBom)
](https://github.com/openscopeproject/InteractiveHtmlBom).

> [!WARNING]
> The amplifier output is designed for the speaker impedance and power limits of the TAS5805M and the available PoE 
> power budget. Check the datasheet before connecting speakers.

## License

SonicPort is licensed under the MIT License. See [LICENCE](LICENCE) for details.
