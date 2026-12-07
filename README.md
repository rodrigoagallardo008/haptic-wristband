# Modular haptic wristband

[Rodrigo Gallardo’s project index](https://www.rodrigogallardo.com/projects) · [Grasshopper definition](<grasshopper/band%20paramteric%20modle.gh>)

**Rodrigo A. Gallardo · MIT MAS.863, How to Make Almost Anything · Fall 2025**

![The haptic wristband worn on a forearm, with the white fabric liner, black printed enclosure, and wiring visible.](images/wristband-prototype.webp)

How can a wearable cue tell someone to move left or rotate while their eyes stay on an assembly? This set of five Arduino sketches tests those directions with three vibration motors arranged across the wrist. Each sketch runs one repeating cue. The course project also explored an eight-motor band, a stitched liner, and a printed enclosure. [Illustrated build log and demonstration film](https://fab.cba.mit.edu/classes/863.25/people/RodrigoGallardo/)

![Exploded axonometric drawing of the wristband, showing the electronics and structural layers above the wrist.](images/wristband-assembly.jpg)

*Exploded assembly drawing by Rodrigo A. Gallardo, reproduced from the project archive.*

## The parametric band outline

Two rectangles share an XY plane and one width slider. Their lengths are independent. The saved widths and lengths are in Rhino model units.

```text
Rectangle 1    X Size = 3    Y Size = 10
Rectangle 2    X Size = 3    Y Size = 5
```

| Component output | Connected input |
| --- | --- |
| `XY Plane · Plane` | `Rectangle · Plane` |
| `Number Slider` | `Rectangle · X Size` |
| `Number Slider` | `Rectangle · Y Size` |

Open this six-component outline study in Rhino 8 Grasshopper. Changing the shared X slider changes both widths. The firmware below drives the vibration cues.

## What each sketch plays

| Sketch | Motor sequence | Timing in the source |
| --- | --- | --- |
| [Left](firmware/3_Left/3_Left.ino) | Two clicks on channel 7 | 80 ms between trigger commands, then 600 ms before the pattern repeats |
| [Right](firmware/3_Right/3_Right.ino) | Two clicks on channel 2 | Same timing as Left |
| [Clockwise](firmware/3_Rotate_Clockwise/3_Rotate_Clockwise.ino) | A rising and falling pulse on 7 → 1 → 2 | 40 ms between motors and 300 ms before the next sweep |
| [Counterclockwise](firmware/3_Rotate_CounterClockwise/3_Rotate_CounterClockwise.ino) | A rising and falling pulse on 2 → 1 → 7 | 20 ms between motors and 160 ms before the next sweep |
| [On Array](firmware/3_OnArray/3_OnArray.ino) | One click each on 1 → 2 → 7 | 300 ms after each trigger, then another 700 ms before repeating |

The rotation sketches also differ in intensity settings. Clockwise uses steps of 30 with a configured ceiling of 220. Counterclockwise uses steps of 20 with a ceiling of 255. The channel order and timing above come from the archived firmware. The broader course write-up describes a simultaneous array cue. This particular `3_OnArray.ino` cycles through the channels individually.

## How the motors are wired

The XIAO selects one multiplexer channel at a time. Each channel has its own DRV2605L, so the same I²C address, `0x5A`, can reach three different motors. The clockwise sketch selects **7 → 1 → 2** to move the cue from left to middle to right. [Clockwise firmware](firmware/3_Rotate_Clockwise/3_Rotate_Clockwise.ino)

![Signal diagram showing the XIAO feeding the multiplexer at 0x70. Channels 7, 1, and 2 connect to individual DRV2605L drivers for the left, middle, and right motors.](images/haptic-signal-path.svg)

On the linked breakouts, connect XIAO **D4 (SDA)** and **D5 (SCL)** to the multiplexer’s SDA and SCL. For each numbered channel, connect **SD** to the driver’s SDA and **SC** to its SCL. Connect that motor’s two leads to the driver’s **+** and **−** terminals. Use a common ground and 3.3 V I²C logic with the XIAO. [XIAO pinout](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) · [Multiplexer pinout](https://learn.adafruit.com/adafruit-tca9548a-1-to-8-i2c-multiplexer-breakout/pinouts) · [Driver pinout](https://learn.adafruit.com/adafruit-drv2605-haptic-controller-breakout/pinouts)

## Parts to buy

Use the **three-motor** column to run the five sketches in this repository. The **eight-motor** column covers the electronics for the full course prototype. The linked coin motor is a retail option for the ERM motor type specified by the firmware.

| Part | Three-motor qty. | Eight-motor qty. | Unit price (USD) | Supplier |
| --- | ---: | ---: | ---: | --- |
| XIAO ESP32S3 | 1 | 1 | $7.49 | [Seeed Studio · 113991114](https://www.seeedstudio.com/XIAO-ESP32S3-p-5627.html) |
| TCA9548A 8-channel I²C multiplexer breakout | 1 | 1 | $6.95 | [Adafruit · 2717](https://www.adafruit.com/product/2717) |
| DRV2605L haptic driver breakout | 3 | 8 | $7.95 | [Adafruit · 2305](https://www.adafruit.com/product/2305) |
| Two-wire ERM coin vibration motor | 3 | 8 | $1.95 | [Adafruit · 1201](https://www.adafruit.com/product/1201) |

**Electronics subtotal** · $44.14 for three motors or $93.64 for eight, using US retail prices checked December 6, 2026. Shipping, tax, power, and fabrication supplies are additional.

For a bench build, gather a USB-C data cable, hookup wire, and headers or connectors. For the wearable, the course build used PLA for the frame, TPU for the flexible ends, stretch polyester-blend fabric, thread and adhesive for the liner, and a 9 V battery with a 5 V step-down regulator for untethered power. [Original build notes and materials list](https://fab.cba.mit.edu/classes/863.25/people/RodrigoGallardo/)

## Open and run one cue

1. Use the XIAO ESP32S3 board with an eight-channel I²C multiplexer at address `0x70`. Each of the three active channels has its own DRV2605L driver and ERM vibration motor. The sketch comments map 7 to the left, 1 to the middle, and 2 to the right.
2. In Arduino IDE, install Espressif’s **esp32** board package, select **XIAO_ESP32S3**, and install **Adafruit DRV2605 Library** with its **Adafruit BusIO** dependency. [Board setup](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/) · [Driver library](https://github.com/adafruit/Adafruit_DRV2605_Library)
3. Open one `.ino` from its matching folder in `firmware/`. Verify and upload that sketch. Open Serial Monitor at **115200 baud**. The firmware waits for Serial, then reports whether it found a driver on each of the three channels.
4. Read the first cycle against the table above. If a channel reports `DRV2605 NOT found`, check the mux channel, driver connection, and common ground before interpreting the cue.

## Compile a cue from the terminal

With Arduino CLI 1.2.2 installed, run these commands from the repository root. They use the same board core and libraries as the firmware build on GitHub.

~~~sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.0.7 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install "Adafruit BusIO@1.16.2"
arduino-cli lib install --no-deps "Adafruit DRV2605 Library@1.2.4"
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32S3 firmware/3_Left
~~~

The compile step checks the left-cue firmware without a connected board. To feel the cue, upload that sketch to the wired XIAO using the board and port selected in Arduino IDE.

## Reproducing the release

The five sketches are byte-for-byte copies of the course archive. In this folder, `sha256sum -c SHA256SUMS` verifies their contents. To check a newly recovered source folder, compare the corresponding filenames and hashes before replacing a sketch. Build settings for the archive use Arduino CLI 1.2.2, the ESP32 board core 3.0.7, Adafruit DRV2605 Library 1.2.4, and Adafruit BusIO 1.16.2.

Schematic, CAD, and assembly photographs for the wider prototype are documented in the [course build log](https://fab.cba.mit.edu/classes/863.25/people/RodrigoGallardo/). Physical motor response requires the wired prototype.

## Fabrication files

| File | How to use it |
| --- | --- |
| [Sleeve cutting pattern (DXF)](fabrication/patterns/sleeve-outline.dxf) | Import at 1:1 in inches. The source drawing declares inch units. Check a known length in your CAD tool before cutting fabric. |
| [Outline drawing (PDF)](fabrication/patterns/fabric-outline-reference.pdf) | Visual reference from the final project folder. Use the DXF for cutting scale. |
| [KiCad board and schematic](electronics/pcb/) | Open the project file to inspect the copper layout and the matching circuit schematic. |

## Wristband print meshes

The December 10 fabrication folder contains a paired PLA and TPU export. The two binary STL meshes have been checked for readable triangle records. The build log identifies the rigid frame and housing as PLA and the flexible ends as TPU. Later fit revisions exist, and the exact files used for the photographed wristband are unconfirmed.

[Download the source archive](downloads/wristband-print-meshes.zip)
