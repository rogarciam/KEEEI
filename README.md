<div align="center">

<img src="modelos-3d/a-ranura-vertical/img/carcasa-a.gif" width="320" alt="KEEEI enclosure spinning and exploding into its parts">

# KEEEI

**Is anyone in the room?** Ask the keys.

[![Telegram channel](https://img.shields.io/badge/channel-Telegram-26A5E4?logo=telegram)](https://t.me/+d0Bn9vQw8NdlMzM0)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange?logo=platformio)](docs/compilar.md)

**English** · [Español](README.es.md)

</div>

KEEEI is the connected key holder of the IEEE Student Branch room at the
University of Zaragoza (*el cubo*). Whoever opens the room drops the keys into
the slot, and whoever leaves takes them. Every time the keys go in or out, a
Telegram channel updates itself and shows a single message, the latest one:

| Keys in | Keys out |
|:---:|:---:|
| 🟢 **Hay alguien en el cubo.** *(Someone is in the room.)* | 🔴 **No hay nadie en el cubo.** *(Nobody is in the room.)* |

<p align="center"><img src="docs/img/instalado.jpg" width="420" alt="KEEEI mounted on the wall of the room, keys in and green LED on"><br><sub>The real one, on the wall (QR code hidden).</sub></p>

## How it works

An ESP32 reads a microswitch pressed by the key fob and posts the state to the
channel. It stores the last confirmed state in flash, so after a power or Wi-Fi
outage it only posts if something actually changed.

| LED | Meaning |
|---|---|
| Solid green or red | Keys in or out, message delivered |
| Fast blinking green or red | Sending the message |
| Both blinking fast | No Wi-Fi or Telegram unreachable, retrying |
| Both blinking slowly | Booting |
| Both solid | Receiving new firmware over Wi-Fi |

Under the hood:

- **FreeRTOS:** the HTTPS request blocks for 1–2 s, so it runs in its own task
  on core 0. The main loop keeps reading the sensor and driving the LEDs, and
  hands messages over through a queue.
- **State machine:** non-blocking, in `loop()`. It compares the *level* of the
  debounced sensor, not its edges, so a change that happens while a message is
  being sent is never lost.
- **Persistence:** the last delivered state lives in NVS and is written only
  after Telegram confirms delivery.
- **OTA updates:** password-protected over-the-air firmware updates, using the
  ESP32's two application partitions.
- **HTTPS:** TLS against the Telegram Bot API with root certificate validation.

## The enclosure

The one on the wall is **A · Vertical slot**: a 47 × 49 × 90 mm wall-mounted
box in 6 parts, designed parametrically in Onshape (FeatureScript) for FDM
printing. The mechanism lives in a separate cartridge, so if the key fob does
not click you only reprint that part.

➡️ [Parts, printing and assembly of enclosure A](modelos-3d/a-ranura-vertical) *(in Spanish)*

### Two other options

Two more designs came up along the way. They use the same electronics and the
same cartridge, but **have not been printed yet**.

<table>
<tr>
<td align="center" width="50%"><img src="modelos-3d/b-organica/img/carcasa-b.gif" height="200" alt="Enclosure B"><br><b>B · River stone</b><br>Wall-mounted, organic shape · 6 parts<br><a href="modelos-3d/b-organica">see the enclosure</a></td>
<td align="center" width="50%"><img src="modelos-3d/c-mascota/img/carcasa-c.gif" height="200" alt="Enclosure C"><br><b>C · Keko</b><br>Desktop robot that eats your keys · 9 parts<br><a href="modelos-3d/c-mascota">see the enclosure</a></td>
</tr>
</table>

## Build your own

Want one for your club, flat or workshop? This is everything you need, in
order. The detailed guides are in Spanish.

1. **Get the parts.** An ESP32, a roller microswitch, two LEDs, a small
   perfboard and a few screws. Full list in [hardware](docs/hardware.md).
2. **Print an enclosure.** Pick one of the three. Each comes with STL files,
   print orientation for every part and whether it needs supports.
3. **Solder the electronics.** Microswitch to GPIO 19, green LED to 25, red
   LED to 26. Where everything goes inside the box: [hardware](docs/hardware.md).
4. **Create the Telegram channel** and add your bot as an administrator
   ([telegram](docs/telegram.md)).
5. **Add your secrets.** Copy `include/secrets.h.example` to
   `include/secrets.h` and fill in the Wi-Fi, bot token, `chat_id` and OTA
   password. It is in `.gitignore`, so it is never committed.
6. **Flash the firmware.** The first time over USB; after that you can update
   it over Wi-Fi ([build and flash](docs/compilar.md)).
7. **Assemble and mount it.** Put the keys in and out a couple of times and
   check that the channel changes.

If you get stuck, the troubleshooting table in
[docs/compilar.md](docs/compilar.md#si-algo-va-mal) covers the usual problems.

## Repository layout

| Folder | Contents |
|---|---|
| `src/`, `include/`, `platformio.ini` | Firmware ([how it works](docs/firmware.md)) |
| `modelos-3d/` | The three enclosures (Onshape source, STL files and instructions) and render scripts |
| `docs/` | Hardware, Telegram, build, [design decisions](docs/decisiones/README.md) and [posters](docs/poster/README.md) |

## What I learned

RTOS, state machines, OTA, NVS, HTTPS, soldering and design for 3D printing,
mapped to the [Embedded Engineering Roadmap](https://github.com/m3y54m/Embedded-Engineering-Roadmap):
[docs/aprendizajes.md](docs/aprendizajes.md) *(in Spanish)*.

Want to propose a change? See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

Firmware under the [MIT License](LICENSE). 3D models, posters and
documentation under [CC BY-SA 4.0](LICENSE-CC-BY-SA.md). The IEEE name and
logo are registered trademarks of IEEE and are not covered by either license.

<div align="center"><sub>Made at the IEEE Student Branch of the University of Zaragoza.</sub></div>
