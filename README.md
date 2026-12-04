# Smart Gate Lock System

A retrofit controller for an existing wired parking-door lock and camera-monitoring panel. The original system uses indoor buttons; this project adds two ways to request the same door-opening action: **Blynk over the Internet** and a **battery-powered LoRa handheld transmitter** that works locally without Internet access.

| Handheld LoRa transmitter | Receiver installed with the existing panel |
| --- | --- |
| ![Completed LoRa transmitter enclosure](images/transmitter-final.jpg) | ![ESP8266 receiver integrated with the wired control panel](images/receiver-pcb.jpg) |

## System overview

| Path | Sequence |
| --- | --- |
| Remote | Blynk button → Wi-Fi/Internet → receiver ESP8266 → brief pulse on the existing wired unlock input |
| Local/offline | Handheld button → 433 MHz LoRa transmitter → receiver LoRa module → the same wired unlock input |

The receiver is built around an **ESP8266 development board** and a LoRa radio connected to the existing wired controller. The compact transmitter uses an **ESP8266-WROOM board**, LoRa module, small Li-ion battery, and a TP4056 charging module inside a custom 3D printed enclosure. The transmitter gives local wireless control when the Internet or Blynk service is unavailable. It waits for a LoRa acknowledgment and blinks its onboard LED twice after receiving one.

![Receiver ESP8266 board and wiring](images/receiver-microcontroller.jpg)

## Control and firmware

The [receiver sketch](firmware/LoRa_Receiver/LoRa_Receiver.ino) uses Blynk.Edgent for provisioning and cloud connectivity. A press on Blynk virtual pin **V1** requests an unlock. The receiver pulses its lock output for **300 ms** to actuate the existing wired control input. The camera output is initialized but has no separate control action in the supplied firmware.

The [transmitter sketch](firmware/LoRa_Transmitter/LoRa_Transmitter.ino) debounces the handheld button, sends a command over **433 MHz LoRa**, and waits up to **1 second** for an acknowledgment. The receiver accepts that command, replies with `ACK`, and invokes the same unlock pulse. The sketches use the Arduino `SPI` and `LoRa` libraries, along with the Blynk library and the bundled Blynk.Edgent helper headers on the receiver.

| Function | Transmitter | Receiver |
| --- | --- | --- |
| LoRa chip select | D8 | D8 |
| LoRa reset | D0 | D3 |
| LoRa DIO0 | D2 | D1 |
| Button | D1, external pulldown | — |
| Lock interface | — | D2, active-high 300 ms pulse |
| Camera interface | — | D0, initialized low; no action handler |

The existing door panel remains the lock controller. Verify its button-input voltage and isolation before connecting an ESP8266 output; the uploaded materials do not include a circuit schematic or measured interface voltage.

### Configure the sketches

1. In each sketch folder, copy `LocalConfig.example.h` to `LocalConfig.h`. The latter is ignored by Git.
2. Enter the **same private LoRa command** in both local config files. Set the receiver's Blynk template ID and name in its local config. Blynk.Edgent provisions the device's Wi-Fi and auth token; no live credentials are committed here.
3. In the Arduino IDE, select the appropriate ESP8266 board, install the `LoRa` and Blynk libraries, and open each `.ino` from its own folder with the included headers alongside it.
4. Check the LoRa pin map, frequency, radio module supply, and antenna before flashing. Configure the Blynk control on V1 for a press value of `1`.

The public sketches omit the command used on the installed system. A simple fixed LoRa string is vulnerable to radio capture and replay, so this demonstration code should not be relied on as the sole security control for an exposed lock. For a deployed access-control system, use authenticated commands with replay protection and keep credentials private. The `ACK` confirms a radio reply, not that the door physically opened.

## Transmitter build

| Internal assembly | Battery and charging circuit | Lid opened |
| --- | --- | --- |
| ![Transmitter circuit and antenna](images/transmitter-circuit-back-1.jpg) | ![Li-ion battery and TP4056 charger assembly](images/transmitter-circuit-back-2.jpg) | ![Transmitter inside the printed case with the lid open](images/transmitter-lid-open.jpg) |

The [CAD folder](cad/) includes the bottom body, top lid, switch slider, light diffuser, and antenna-style cover as STL files. The [assembly notes](docs/assembly-notes.md) map the parts and explain the code and hardware boundaries. The enclosure holds the controller, battery, charging module, button, and LoRa antenna.

## Project files

| Location | Contents |
| --- | --- |
| [`firmware/LoRa_Receiver/`](firmware/LoRa_Receiver/) | Receiver sketch and Blynk.Edgent helper headers |
| [`firmware/LoRa_Transmitter/`](firmware/LoRa_Transmitter/) | Handheld transmitter sketch |
| [`cad/`](cad/) | Five printable transmitter STL parts |
| [`images/`](images/) | Receiver installation and transmitter build photos |
| [`docs/assembly-notes.md`](docs/assembly-notes.md) | Wiring, enclosure, and setup notes |

The Blynk.Edgent helper headers are based on Blynk's example code; the upstream copyright and MIT notice are recorded in [third-party notices](docs/THIRD_PARTY.md).

## License

Original project files are available under the [MIT License](LICENSE). Bundled Blynk example-derived files retain their upstream notice.

## Star this project

If you like this project, please consider giving the repository a ⭐ on GitHub.
