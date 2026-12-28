# Supported hardware

MMKeypad runs on off-the-shelf ESP32 development boards and on repurposed
Control4 T3 touch panels. One firmware source tree covers all of them; the build
target is selected by `./board.sh <alias>` (see
[`firmware-idf/README.md`](../firmware-idf/README.md)). Pin assignments for every
board are in [`firmware-idf/main/board.h`](../firmware-idf/main/board.h), the
single source of truth.

## ESP32 boards (native ESP-IDF firmware)

These are all commodity boards you can buy today, and the firmware needs nothing
else. Pick the one that matches how you want to mount and power the unit. The one
custom board is optional: the [PoE backbox board](#poe-backbox-board-for-ws43)
for `ws43`, below.

| `board.sh` | Board | SoC | Network | Display | Audio | Buy |
|------------|-------|-----|---------|---------|-------|-----|
| `ws43` | Waveshare ESP32-P4-WIFI6-Touch-LCD-4.3 | ESP32-P4 (+ C6 for Wi-Fi) | Wi-Fi 6 via onboard ESP32-C6 (`esp_hosted`) | 480×800 portrait DSI, touch | ES8311 + ES7210 dual-mic + HW AEC, SIP | [Waveshare](https://www.waveshare.com/esp32-p4-wifi6-touch-lcd-4.3.htm) |
| `nano` | Waveshare ESP32-P4-NANO + 10.1" DSI | ESP32-P4 | Ethernet (PoE) + Wi-Fi | 800×1280 DSI, touch | ES8311 + ES7210 dual-mic + HW AEC, SIP | [Waveshare](https://www.waveshare.com/esp32-p4-nano.htm) |
| `poe` | Waveshare ESP32-P4-POE-ETH-NH | ESP32-P4 | Ethernet (802.3af PoE) | headless | ES8311 + NS4150B + mic, SIP | [Waveshare](https://www.waveshare.com/esp32-p4-poe-eth.htm) |
| `matrix` | Generic ESP32-S3 devkit + 64×64 HUB75 panel | ESP32-S3-WROOM-1 | Wi-Fi | 64×64 RGB LED (art-only) | none | any ESP32-S3-WROOM-1 N16R8 devkit |

Notes:

- **`ws43`** is the **reference panel** — a 4.3" portrait touch unit on the
  ESP32-P4, with Wi-Fi 6 through the onboard ESP32-C6 (`esp_hosted`) and the
  ES8311 + ES7210 dual-mic + hardware-AEC audio path. Best starting point, and
  the most complete intercom keypad. [What its back looks like](img/ws43-back.jpg).
- **`nano`** is the large 10.1" panel — the same P4 dual-mic + AEC audio, wired
  (PoE) with Wi-Fi also available.
- **`poe`** is a headless wired node — no display, just the protocol server, SDDP
  discovery, the settings/OTA web server, and the ES8311 + SIP audio path. Use it
  where you want a room's intercom/announcement endpoint without a screen.
- **`matrix`** reuses the whole now-playing pipeline but paints the cover art onto
  a 64×64 HUB75 LED matrix instead of an LCD — no touch, no audio. See
  [`firmware-idf/BOARD-s3_matrix.md`](../firmware-idf/BOARD-s3_matrix.md).

### PoE backbox board (for `ws43`)

The [NuVoxel PoE backbox board](https://github.com/nuvoxel/poe-backbox) plugs onto
the `ws43` panel's 40-pin back header and adds PoE power, wired Ethernet and the
24-LED halo, so the keypad mounts in a wall on one network cable. Its KiCad files,
pinout and known issues are in that repository; it is also
[sold assembled](https://shop.nuvoxel.com/products/nuvoxel-poe-panel-board).

| Revision | State | Enclosure |
|---|---|---|
| Rev C | Built and in use. Read its [known issues](https://github.com/nuvoxel/poe-backbox/blob/main/docs/KNOWN-ISSUES.md) first | [`hardware/enclosure/`](../hardware/enclosure/), files named `revC` |
| Rev E | Ready to order, not ordered yet ([what changed](https://github.com/nuvoxel/poe-backbox/blob/main/docs/REV-E.md)) | same folder, files named `revE` |

The regular `ws43` image runs with or without the board: it uses Ethernet when it
finds the board and Wi-Fi when it does not. Use release 2026.09.03 or later on a
wired Rev C board.

The `matrix` target needs a plain ESP32-S3-WROOM-1 N16R8 devkit (16 MB flash /
8 MB PSRAM) — **not** the lcdwiki keypad board — plus any HUB75 64×64 panel and
the wiring in `BOARD-s3_matrix.md`.

## Control4 T3 panels (Linux firmware)

The [`firmware-linux-t3/`](../firmware-linux-t3/) build turns a **repurposed
Control4 T3 in-wall touchscreen** (RK3188, EOL) into an MMKeypad, running the same
UI and protocol code as the ESP boards on a from-scratch musl/Linux userspace.
This is second-life use of hardware you already own — see
[`reference/t3-control4/`](../reference/t3-control4/) for the full teardown,
the two panel variants, the access method, and how to build/flash a unit.

![A Control4 T3 panel on a kitchen wall, running MMKeypad](img/t3-kitchen.jpg)

## What the UI looks like

Rendered by the headless simulator from the real `ui.c`
([`firmware-linux-t3/sim/`](../firmware-linux-t3/sim/)), which draws the shared UI
at each panel's resolution — so these are the actual layouts the firmware
produces, not mockups. The same code reflows from a 10" landscape panel down to a
240×320 keypad.

### 10.1" landscape — `nano` (1280×800)

![MMKeypad UI on a 1280×800 landscape panel](img/ui-nano-1280x800.png)

### 4.3" portrait — `ws43` (480×800)

![MMKeypad UI on a 480×800 portrait panel](img/ui-ws43-480x800.png)

To regenerate these on your own machine:

```sh
cd firmware-linux-t3/sim
./render.sh      # writes shots/*.png at every panel resolution
```
