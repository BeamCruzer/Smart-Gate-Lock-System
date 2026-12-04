# Smart Gate Lock System — Assembly Notes

## Architecture

The installed wired lock/camera-monitoring unit already provides indoor button control. The receiver adds an ESP8266 development board and LoRa radio to request the wired unlock action. It supports a Blynk V1 request over Wi-Fi and a local LoRa request from the handheld transmitter. Both paths call the same `unlock()` function, which asserts the lock output for 300 ms. The receiver sketch initializes a camera output low, but no separate camera command is implemented in these files.

The transmitter consists of an ESP8266-WROOM board, LoRa module, pushbutton, Li-ion cell, TP4056 charging module, and antenna in the printed housing. The uploaded photos show the assembled controller, charging board, battery, and enclosure. Exact supply wiring, protection components, antenna matching, and the interface voltage of the existing wired panel are not specified by a schematic in the source folder.

## Pin assignments in the uploaded sketches

| Connection | Transmitter | Receiver |
| --- | --- | --- |
| LoRa SS | D8 | D8 |
| LoRa RST | D0 | D3 |
| LoRa DIO0 | D2 | D1 |
| Pushbutton | D1 with external pulldown, active high | — |
| Lock output | — | D2, active-high pulse |
| Camera output | — | D0, initialized low |
| Status LED | Built-in ESP8266 LED, active low | Blynk.Edgent board indication |

The radio frequency in both sketches is 433 MHz. Confirm the chosen module's pinout and logic levels before wiring; do not connect an ESP8266 output straight across an unknown-voltage panel button without checking the electrical interface and providing isolation where needed.

## Radio and Blynk behavior

- The transmitter sends one command on a debounced button press and waits up to 1 second for `ACK`.
- The receiver replies to the matching LoRa command, then pulses the wired unlock output.
- Blynk V1 triggers only on a press-state value of `1` in the published receiver sketch.
- Blynk.Edgent stores provisioned Wi-Fi and cloud credentials on the device; template settings and the local radio command belong in untracked `LocalConfig.h` files.
- The receiver's Blynk.Edgent helper files came with the supplied code bundle. The additional receiver polling in `app_loop()` and main `loop()` follows the supplied structure.

The publicly posted source does not include the installed radio command. The radio message and acknowledgment in this project do not implement cryptographic authentication or replay protection; treat the code as a prototype and add authenticated, fresh commands before using it as a security boundary.

## 3D printed enclosure

| STL | Role |
| --- | --- |
| [`bottom-body.stl`](../cad/bottom-body.stl) | Main transmitter housing |
| [`top-lid.stl`](../cad/top-lid.stl) | Removable cover |
| [`switch-slider.stl`](../cad/switch-slider.stl) | Power switch actuation piece |
| [`light-diffuser.stl`](../cad/light-diffuser.stl) | Indicator light opening |
| [`antenna-style-cover.stl`](../cad/antenna-style-cover.stl) | Antenna-side cover detail |

Test-print and fit the slider, lid, and antenna clearance before final assembly. The photos in `images/` show both the exposed transmitter electronics and the finished case.
