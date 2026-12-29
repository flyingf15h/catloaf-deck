# catloaf-deck

A cat-shaped music player and speaker built on a custom 4-layer PCB. The board has an ESP32-S3, battery charging and protection, a 3.3V regulator, a 5V boost converter, a speaker amp, a headphone DAC and amp, and an LED matrix driver.

The music player plays MP3s from a microSD card through its speaker or wired headphones using either USB-C or a headphone jack. The front has a 2-inch screen, an 84-LED matrix, three mechanical keys, a joystick and a volume knob. The components on the back are contained inside a custom case beneath the board.

I made this because I wanted a portable multiuse music player x macropad that I could repurpose for other functions if I ever got tired of a music player. The board outline is shaped after Pusheen.

<img src="images/assembly.png" alt="full assembly" width="60%">

## Schematic

The full schematic is in [hardware/catloaf.pdf](hardware/catloaf.pdf).

USB-C, charger and battery protection:

![USB-C, charger and battery schematic](images/schematic_power.png)

Power switch, 3.3V regulator and 5V boost:

![regulator schematic](images/schematic_regulators.png)

ESP32-S3:

![ESP32 schematic](images/schematic_esp32.png)

Speaker amp and microSD:

![speaker amp and microSD schematic](images/schematic_audio.png)

\* The speaker has no connector, its wires solder straight to the J2 pads on the back of the board.

Headphone jack:

![headphone jack schematic](images/schematic_headphones.png)

Controls, screen and USB-C headphones:

![controls and USB-C headphones schematic](images/schematic_controls.png)

LED matrix:

![LED matrix schematic](images/schematic_matrix.png)

## PCB

KiCad files and gerbers are in [hardware](hardware). The board is 4 layers with LEDs and controls on the front and everything else on the back. 

<img src="images/pcb_front.png" alt="pcb front" width="48%"> <img src="images/pcb_back.png" alt="pcb back" width="48%">

Layout:

<img src="images/layout_front.png" alt="front layout in KiCad" width="48%"> <img src="images/layout_back.png" alt="back layout in KiCad" width="48%">

**Components**
- ESP32-S3-WROOM-1 (N8R2), main chip
- TP4056, charges the battery from USB-C
- DW01A + HJ8205, battery protection
- SRV05-4, ESD protection on USB
- ME6211, 3.3V regulator
- TPS61023, 5V boost for the amp and LEDs
- AO3401A x2 + SS34, sends 5V out of the USB-C port for headphones
- MAX98357A, speaker amp
- PCM5100A, DAC for the headphone jack
- PAM8908, headphone amp
- IS31FL3731, LED driver
- microSD slot
- ST7789 2" screen
- previous, play, next keys
- joystick and EC11 volume knob

## Wiring

Screen, battery and speaker are off the board

<img src="images/wiring.png" alt="wiring diagram" width="60%">

## CAD

The case is an open top tray to contain the electronics beneath the main board. The board screws onto four posts, and there are cutouts for USB-C, the power switch and the microSD card. The speaker and battery will be held in place with foam tape.

- FreeCAD source: [CAD/case.FCStd](CAD/case.FCStd)
- Full assembly: [CAD/assembly.step](CAD/assembly.step)
- Case only: [CAD/case.step](CAD/case.step), [CAD/case.stl](CAD/case.stl)
- Joystick cap: [CAD/joystick_cap.FCStd](CAD/joystick_cap.FCStd), [CAD/joystick_cap.step](CAD/joystick_cap.step), [CAD/joystick_cap.stl](CAD/joystick_cap.stl)

<img src="images/case_render.png" alt="case" width="60%">

Exploded view:

<img src="images/exploded.png" alt="exploded view" width="60%">

## Firmware

WIP firmware is in [firmware](firmware/catloaf). Currently written to play songs from the microSD, use the keys and volume knob for playback and volume control, view the current song and play time on the screen, and connect USB-C headphones. It also drives the LED matrix (currently just makes eyes) and allows you to upload songs to the microSD card via USB drive from a computer.

Unfinished: joystick up/down, battery level, better screen graphics, sound wave visualization on led matrix

## Libraries and references

- ESP32-audioI2S 3.4.2 schreibfaul1 (newer versions don't work with the USB-C headphones) - https://github.com/schreibfaul1/ESP32-audioI2S
- Adafruit ST7735 and ST7789 Library Adafruit - https://github.com/adafruit/Adafruit-ST7735-Library
- Adafruit GFX Library Adafruit - https://github.com/adafruit/Adafruit-GFX-Library
- Arduino core for the ESP32 (SD_MMC, SPI, USB, USBMSC) Espressif - https://github.com/espressif/arduino-esp32
- SD2USBMSC example Espressif - https://github.com/espressif/arduino-esp32/blob/master/libraries/SD_MMC/examples/SD2USBMSC/SD2USBMSC.ino
- usb_host_uac Espressif - https://components.espressif.com/components/espressif/usb_host_uac
- keyswitch-kicad-library perigoso - https://github.com/perigoso/keyswitch-kicad-library
- KEA Choc keycaps Kea Workshop (keycap model in the assembly, CC BY-NC 4.0) - https://github.com/klouderone/KEA-choc-keycaps
- SparkFun KiCad Libraries SparkFun (microSD card model in the assembly) - https://github.com/sparkfun/SparkFun-KiCad-Libraries

## Journal

The journal is in [JOURNAL.md](JOURNAL.md).

## AI assistance

AI assistance was used in code and debugging.

## License

[MIT](LICENSE), except for the third party files and models listed above, which keep their own licenses.

## BOM

Prices are in USD. The full version is in [BOM.csv](BOM.csv).

| Part | For | Qty | Total (USD) | Link |
|---|---|---|---|---|
| **Main board** | | | | |
| ESP32-S3-WROOM-1-N8R2 | main chip, wifi + bluetooth | 1 | 4.70 | [LCSC](https://www.lcsc.com/product-detail/C2913204.html) |
| TS-1187A button | reset and boot | 2 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C318884.html) |
| **USB-C power + battery** | | | | |
| USB-C port (HRO TYPE-C-31-M-12) | charging and flashing | 1 | 0.19 | [LCSC](https://www.lcsc.com/product-detail/C165948.html) |
| 5.1kΩ resistor 0402 | CC pull downs so chargers give 5V | 2 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25905.html) |
| SRV05-4 | ESD protection on the USB lines | 1 | 0.09 | [LCSC](https://www.lcsc.com/product-detail/C7420376.html) |
| TP4056 | LiPo charger | 1 | 0.18 | [LCSC](https://www.lcsc.com/product-detail/C16581.html) |
| green LED 0603 | lights up when charged | 1 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C965804.html) |
| DW01A | battery protection | 1 | 0.05 | [LCSC](https://www.lcsc.com/product-detail/C351410.html) |
| HJ8205 | battery protection MOSFETs | 1 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C20069150.html) |
| JST PH 2 pin | battery connector | 1 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C173752.html) |
| ME6211C33M5G | 3.3V regulator | 1 | 0.06 | [LCSC](https://www.lcsc.com/product-detail/C82942.html) |
| TPS61023DRL | 5V boost for the amp and LEDs | 1 | 0.24 | [LCSC](https://www.lcsc.com/product-detail/C919459.html) |
| 1uH inductor 4x4mm | for the boost | 1 | 0.06 | [LCSC](https://www.lcsc.com/product-detail/C52024144.html) |
| 200kΩ resistor 0402 | boost feedback | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25764.html) |
| 27kΩ resistor 0402 | boost feedback | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25771.html) |
| 470kΩ resistor 0402 | amp enable line | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25790.html) |
| SS34 | diodes for the power path and usb-c headphones | 2 | 0.07 | [LCSC](https://www.lcsc.com/product-detail/C8678.html) |
| AO3401A | P-MOSFETs for the power switches | 4 | 0.41 | [LCSC](https://www.lcsc.com/product-detail/C15127.html) |
| 2N7002 | turns on 5V for usb-c headphones | 1 | 0.02 | [LCSC](https://www.lcsc.com/product-detail/C8545.html) |
| MSK12C02 slide switch | power switch | 1 | 0.06 | [LCSC](https://www.lcsc.com/product-detail/C431540.html) |
| **Audio** | | | | |
| PCM5100A | DAC for the headphone jack | 1 | 1.95 | [LCSC](https://www.lcsc.com/product-detail/C131154.html) |
| PAM8908 | headphone amp | 1 | 0.42 | [LCSC](https://www.lcsc.com/product-detail/C33233.html) |
| MAX98357A | speaker amp | 1 | 1.33 | [LCSC](https://www.lcsc.com/product-detail/C910544.html) |
| CUI SJ1-3525N | 3.5mm headphone jack | 1 | 1.58 | [LCSC](https://www.lcsc.com/product-detail/C20182915.html) |
| 100uF 6.3V 1206 | bulk cap for the amp | 1 | 0.09 | [LCSC](https://www.lcsc.com/product-detail/C15008.html) |
| **LED matrix** | | | | |
| IS31FL3731 | drives the LED matrix | 1 | 1.38 | [LCSC](https://www.lcsc.com/product-detail/C191206.html) |
| purple LED 0603 | matrix LEDs (12 x 7) | 84 | 0.93 | [LCSC](https://www.lcsc.com/product-detail/C51933300.html) |
| **Screen + storage** | | | | |
| 1x8 female header 2.54mm | screen plugs in here | 1 | 0.23 | [LCSC](https://www.lcsc.com/product-detail/C5159938.html) |
| Hirose DM3AT microSD slot | music storage | 1 | 0.89 | [LCSC](https://www.lcsc.com/product-detail/C49260564.html) |
| **Controls** | | | | |
| Kailh Choc hotswap socket | prev / next / play keys | 1 (5 pack) | 3.16 | [AliExpress](https://www.aliexpress.com/item/1005011887359428.html) |
| Alps SKRHABE010 | 5 way joystick | 1 | 0.78 | [LCSC](https://www.lcsc.com/product-detail/C139794.html) |
| EC11E encoder with push switch | volume encoder | 1 | 2.55 | [LCSC](https://www.lcsc.com/product-detail/C370986.html) |
| Plastic encoder knob, D-shaft | fits on the volume encoder | 1 (10 pack) | 4.27 | [AliExpress](https://www.aliexpress.com/item/1005004430070602.html) |
| **Passives** | | | | |
| 100nF 0402 | capacitor | 10 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C1525.html) |
| 10uF 0805 | capacitor | 6 | 0.41 | [LCSC](https://www.lcsc.com/product-detail/C15850.html) |
| 1uF 0402 | capacitor | 7 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C52923.html) |
| 22uF 0805 | capacitor | 4 | 0.95 | [LCSC](https://www.lcsc.com/product-detail/C45783.html) |
| 10nF 0402 | capacitor | 2 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C15195.html) |
| 2.2uF 0402 | capacitor | 7 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C12530.html) |
| 2.2nF 0402 | capacitor | 2 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C1531.html) |
| 2kΩ 0402 | resistor | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C4109.html) |
| 1kΩ 0402 | resistor | 2 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C11702.html) |
| 100Ω 0402 | resistor | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25076.html) |
| 100kΩ 0402 | resistor | 8 | 0.02 | [LCSC](https://www.lcsc.com/product-detail/C25741.html) |
| 10kΩ 0402 | resistor | 14 | 0.04 | [LCSC](https://www.lcsc.com/product-detail/C25744.html) |
| 4.7kΩ 0402 | resistor | 2 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25900.html) |
| 470Ω 0402 | resistor | 2 | 0.01 | [LCSC](https://www.lcsc.com/product-detail/C25117.html) |
| 20kΩ 0402 | resistor | 1 | 0.00 | [LCSC](https://www.lcsc.com/product-detail/C25765.html) |
| **Not on the board** | | | | |
| LiPo battery 2000mAh, 103450, JST PH 2.0 |  | 1 | 8.78 | [AliExpress](https://www.aliexpress.com/item/1005008129110763.html) |
| 1.25" full range speaker, 34mm | speaker, 4 ohm 3W | 1 (pair) | 9.92 | [AliExpress](https://www.aliexpress.com/item/1005010510904231.html) |
| 2" ST7789 IPS screen module, 240x320, 8 pin | color screen | 1 | 5.93 | [AliExpress](https://www.aliexpress.com/item/1005012615180387.html) |
| M2.5 x 6mm self tapping screw | holds the board down in the case | 1 (100 pack) | 2.65 | [AliExpress](https://www.aliexpress.com/item/1005013258767346.html) |
| Kailh Choc V1 switch | prev / next / play keys | 1 (3 pack) | 5.09 | [AliExpress](https://www.aliexpress.com/item/1005006068060256.html) |
| Choc V1 keycaps | caps for the 3 keys | 1 (10 pack) | 5.59 | [AliExpress](https://www.aliexpress.com/item/1005009278324475.html) |
| 32GB microSD card | holds the MP3s | 1 | 8.51 | [AliExpress](https://www.aliexpress.com/item/1005007498167692.html) |
| Solder wire 0.6mm | 63/37 rosin core, 50g | 1 | 5.23 | [AliExpress](https://www.aliexpress.com/item/32889029087.html) |
| No clean flux 10cc | for the LEDs and ESP32 | 1 | 4.05 | [AliExpress](https://www.aliexpress.com/item/1005013542671341.html) |
| ESD-11 tweezers | placing the LEDs | 1 | 2.93 | [AliExpress](https://www.aliexpress.com/item/4000998904611.html) |
| **JLC** | | | | |
| 4 layer PCB | 5 pcs | 1 | 34.50 | JLCPCB |
| Economic PCBA setup | JLC places the bottom side | 1 | 8.24 | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |
| stencil |  | 1 | 1.55 | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |
| SMT assembly |  | 1 | 1.54 | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |
| extended part fee |  | 10 | 30.90 | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |
| nitrogen reflow |  | 1 | 0.86 | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |
| parts for the spare board |  | 1 | 10.16 | JLCPCB |
| shipping | JLC, Global Standard | 1 | 18.33 | JLCPCB |
| minimum quantities | parts I solder | 1 | 4.50 | LCSC |
| shipping | LCSC, to Canada | 1 | 19.89 | LCSC |
| shipping | AliExpress, only the speaker | 1 | 2.55 | [AliExpress](https://www.aliexpress.com/item/1005010510904231.html) |
| **Total with shipping** | | | **219.10** | |
