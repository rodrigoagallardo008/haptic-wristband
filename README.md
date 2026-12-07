# Modular haptic wristband

Five Arduino sketches play directional cues across three motors on the forearm. The final wearable uses an eight-motor fabric liner, a rigid PLA frame, and flexible TPU ends.

![The haptic wristband worn on a forearm, with the white fabric liner, black printed enclosure, and wiring visible.](images/wristband-prototype.webp)

[Vibration test · 11 seconds](https://fab.cba.mit.edu/classes/863.25/people/RodrigoGallardo/assets/FinalProject/Final/VIBRATION_VIDEO_VERTICAL.mp4) · [MIT build log](https://fab.cba.mit.edu/classes/863.25/people/RodrigoGallardo/) · [Portfolio](https://www.rodrigogallardo.com/projects)

## Firmware

| Sketch | Motor channels | Pattern |
| --- | --- | --- |
| [Left](firmware/3_Left/3_Left.ino) | 7 | Double click |
| [Right](firmware/3_Right/3_Right.ino) | 2 | Double click |
| [Clockwise](firmware/3_Rotate_Clockwise/3_Rotate_Clockwise.ino) | 7 → 1 → 2 | Rising and falling pulse |
| [Counterclockwise](firmware/3_Rotate_CounterClockwise/3_Rotate_CounterClockwise.ino) | 2 → 1 → 7 | Faster reverse sweep |
| [On Array](firmware/3_OnArray/3_OnArray.ino) | 1 → 2 → 7 | One click per motor |

Compile from the repository root with Arduino CLI 1.2.2.

~~~sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.0.7 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install "Adafruit BusIO@1.16.2"
arduino-cli lib install --no-deps "Adafruit DRV2605 Library@1.2.4"
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32S3 firmware/3_Left
~~~

In Arduino IDE, select **XIAO_ESP32S3** and upload one sketch. Open Serial Monitor at **115200 baud** to start the cue and check the drivers.

## Parts

| Part | Three-motor qty. | Eight-motor qty. | Unit price (USD) | Supplier |
| --- | ---: | ---: | ---: | --- |
| XIAO ESP32S3 | 1 | 1 | $7.49 | [Seeed Studio · 113991114](https://www.seeedstudio.com/XIAO-ESP32S3-p-5627.html) |
| TCA9548A 8-channel I²C multiplexer breakout | 1 | 1 | $6.95 | [Adafruit · 2717](https://www.adafruit.com/product/2717) |
| DRV2605L haptic driver breakout | 3 | 8 | $7.95 | [Adafruit · 2305](https://www.adafruit.com/product/2305) |
| Two-wire ERM coin vibration motor | 3 | 8 | $1.95 | [Adafruit · 1201](https://www.adafruit.com/product/1201) |

Electronics for the three-motor setup total **$44.14** at the linked US retail prices checked December 6, 2026. The eight-motor setup totals **$93.64**. The wearable also uses stretch fabric, thread, adhesive, wire, and a regulated battery supply.

![Signal diagram showing the XIAO feeding the multiplexer at 0x70. Channels 7, 1, and 2 connect to individual DRV2605L drivers for the left, middle, and right motors.](images/haptic-signal-path.svg)

XIAO D4/D5 carry SDA/SCL to the multiplexer at `0x70`. Each motor has its own DRV2605L at `0x5A`.

## Fabrication

![Exploded axonometric drawing of the wristband, showing the electronics and structural layers above the wrist.](images/wristband-assembly.jpg)

| File | Notes |
| --- | --- |
| [Sleeve pattern · DXF](fabrication/patterns/sleeve-outline.dxf) | Cut at 1:1 in inches. [Outline reference · PDF](fabrication/patterns/fabric-outline-reference.pdf) |
| [PLA and TPU meshes · STL](downloads/wristband-print-meshes.zip) | Paired December 10 exports. The photographed build’s exact revision is unconfirmed. |
| [PCB and schematic · KiCad](electronics/pcb/) | Board layout, schematic, and project file. |
| [Band outline · Grasshopper](<grasshopper/band%20paramteric%20modle.gh>) | Two rectangles share a width of 3 model units. Their lengths are 10 and 5. |

Rodrigo A. Gallardo · MIT MAS.863 · Fall 2025
