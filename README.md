# MMKeypad

![The keypad mounted on a wall, with its halo lit](docs/img/keypad-on-wall.jpg)

A touchscreen **now-playing display, media controller, and SIP intercom
endpoint for Control4**, running on off-the-shelf ESP32 and ARM touch panels.
Shows what's playing in a selected room with cover art, provides transport /
volume / source controls, programmable buttons, and the room's **Control4 x4
favorites** on the home screen, and joins Control4's native intercom as a
standards-based SIP endpoint — all through a custom **Control4 DriverWorks
`.c4z` driver**.

This repository is the whole MMKeypad project: the device firmware, the Control4
drivers, the protocol specification, the hardware documentation (supported ESP32
boards and a full Control4 T3 panel teardown), the design notes behind the
decisions, and the Control4 reverse-engineering. All online service calls are removed. 
Licensed under the **Apache License 2.0** — see [Licensing](#licensing).

**Project page:** [MMKeypad on NuVoxel](https://nuvoxel.com/projects/mmkeypad-in-wall-touchscreen-keypad-for-control4) — the
parts list, print files and build steps, checked against your own workshop when you
sign in. Questions and build logs go in
[Discussions](https://github.com/nuvoxel/MMKeypad/discussions); see
[CONTRIBUTING.md](CONTRIBUTING.md) to help out and [SECURITY.md](SECURITY.md) to
report a vulnerability.

UX inspired by [`esphome-media-player`](https://github.com/jtenniswood/esphome-media-player)
and [`esphome-intercom`](https://github.com/n-IA-hane/esphome-intercom), as well as Control4 X4.

## The pieces

| Part | Path | What it is |
|------|------|------------|
| ESP32 firmware | [`firmware-idf/`](firmware-idf/) | Native ESP-IDF + LVGL, one source tree, four boards (`ws43` / `nano` / `poe` / `matrix` via `./board.sh`). **The device is the TCP server** (`:6700`); the driver dials it. |
| Linux firmware | [`firmware-linux-t3/`](firmware-linux-t3/) | A from-scratch musl/BusyBox Linux + LVGL app for ARM panel hardware, sharing the same UI and protocol code as the ESP build. Includes a **headless simulator** that renders the real UI to PNGs on a desktop. |
| Keypad driver | [`driver-keypad/`](driver-keypad/) | DriverWorks Lua `.c4z` — multi-proxy: primary `keypad` proxy (now-playing, buttons, LEDs) plus an `intercomproxy` sub-proxy, sharing one device connection. |
| Intercom driver | [`driver-intercom/`](driver-intercom/) | Standalone intercom endpoint driver. **Requires files from Control4's DriverWorks SDK that are not in this repo** — see [`driver-intercom/README.md`](driver-intercom/README.md). |
| PoE backbox board | [nuvoxel/poe-backbox](https://github.com/nuvoxel/poe-backbox) (its own repository) | The board behind the wall-mount keypad: PoE power, wired Ethernet and the LED halo, plugged onto the reference panel. KiCad project, fab files, pinout and known issues. |
| In-wall enclosure | [`hardware/`](hardware/) | The printed case, light guide, backing plate and wall bracket for the wall-mount keypad, for both the **Rev C** and **Rev E** backbox boards, with the mechanical reference and header pinout they were designed against. |
| Removal tool | [`print/T3_RemovalTool/`](print/T3_RemovalTool/) | A printable (or laser-cut) spudger for releasing a T3 panel from its wall bracket — a service aid. OpenSCAD source plus a generator script. Worked well enough, but probably could use a few tweaks if someone has a real one they can measure.|
| Supported hardware | [`docs/HARDWARE.md`](docs/HARDWARE.md) | The ESP32 boards the firmware targets, with vendor links, plus some UI screenshots at each panel size. |
| T3 reference | [`reference/t3-control4/`](reference/t3-control4/) | Full teardown of the Control4 T3 touch panel — SoC, audio, display, camera, the two variants, and how to run our firmware on one you own. |

## The wall-mount keypad

The reference build is a 4.3" portrait touch panel that mounts over a US
single-gang box and runs on one network cable:

1. a Waveshare ESP32-P4-WIFI6-Touch-LCD-4.3 (the `ws43` board);
2. the [NuVoxel PoE backbox board](https://github.com/nuvoxel/poe-backbox) on
   its back header. Build it from that repository, or
   [buy it assembled](https://shop.nuvoxel.com/products/nuvoxel-poe-panel-board);
3. the enclosure in [`hardware/`](hardware/). Pick the files for your board:
   Rev C is built and in use; Rev E is ready to order but not ordered yet;
4. the `ws43` firmware and the keypad driver from the
   [latest release](https://github.com/nuvoxel/MMKeypad/releases/latest). The
   same firmware image is meant for both boards, because Rev E keeps Rev C's pins.

The panel also works without the backbox board, on USB power and Wi-Fi.

| Rev C board on the back of the panel | The finished keypad |
|---|---|
| ![The Rev C backbox board plugged onto the panel, with its side lights on](docs/img/backbox-on-panel.jpg) | ![The keypad on a wall, showing a room's home screen](docs/img/keypad-wall-front.jpg) |

![The enclosure for each board revision, exploded and seen from the back](docs/img/enclosure-revC-revE.png)

## Documentation

- **[PROTOCOL.md](PROTOCOL.md)** — the wire contract. One JSON object per line
  over TCP; the device listens on `:6700` and the driver connects out.
- **[ARCHITECTURE.md](ARCHITECTURE.md)** — design rationale and phasing.
- **[OTA.md](OTA.md)** — how firmware updates reach a device: the on-screen
  GitHub-Releases updater, USB flashing, and the T3 overlay swap.
- **[PHASE3-INTERCOM-SIP.md](PHASE3-INTERCOM-SIP.md)** — how the SIP intercom
  endpoint works.
- **[HA-INTEGRATION.md](HA-INTEGRATION.md)** — a scoped Home Assistant
  integration path as an alternative to Control4. **Proposed, not started** —
  today the keypad works with Control4 only.
- **[END-TO-END-TEST.md](END-TO-END-TEST.md)** — bring-up checklist.

### Design notes

- **[docs/DATA-PLANE.md](docs/DATA-PLANE.md)** — how the driver gets media state
  without hammering the Director. Written after streaming audio made a Director
  "basically unusable"; read it before adding polling of any kind.
- **[docs/INTERCOM-ENROLLMENT.md](docs/INTERCOM-ENROLLMENT.md)** — what it takes
  for a third-party SIP endpoint to actually enrol, end to end.
- **[docs/INTERCOM-SPIKE-FINDINGS.md](docs/INTERCOM-SPIKE-FINDINGS.md)** — why the
  intercom is a *separate* driver. The evidence behind "`intercomproxy` must be
  the primary proxy".
- **[docs/SDDP-DISCOVERY.md](docs/SDDP-DISCOVERY.md)** — discovery and binding
  robustness: how a driver finds its own device, and why binding by identity
  beats binding by address.

### Reverse-engineering notes

**[reference/control4/](reference/control4/)** — what Control4's Director and Halo
remote actually put on the wire: the verified command vocabulary, the
now-playing variable schema, how the built-in intercom is wired, and a protocol
capture from a remote. Observed on hardware we own, for interoperability. Start
at [its README](reference/control4/README.md).

## Building

**ESP32 firmware** needs ESP-IDF v5.4. Managed components (LVGL, `esp_codec_dev`,
`esp_media_protocols`, `esp-sr`) are fetched by the build from
`main/idf_component.yml`; they are not vendored here.

```sh
cd firmware-idf
./board.sh ws43 build        # or: nano | poe | matrix
./board.sh ws43 flash monitor
```

See [`firmware-idf/README.md`](firmware-idf/README.md) for the board table and
the pinmap in [`main/board.h`](firmware-idf/main/board.h).

**Linux firmware** cross-compiles with Zig standing in for a musl toolchain, and
builds BusyBox / Dropbear / wpa_supplicant / libre from source. See
[`firmware-linux-t3/README.md`](firmware-linux-t3/README.md) — it has
prerequisites this repo does not ship.

**Drivers** are packaged by `build.sh` in each `driver-*/` directory, which
produces the `.c4z` and drops it in `~/Documents/Control4/Drivers`. Built `.c4z`
files are build artifacts and are not committed; the packaged keypad driver
(`NuVoxelKeypad.c4z`) is attached to each [GitHub Release](https://github.com/nuvoxel/MMKeypad/releases)
next to the firmware it matches. The intercom driver is build-from-source only,
because it packages Control4's SDK templates.

## Flashing a device and connecting it to Control4

The firmware in this repository is **standalone**: it talks to no online service,
is not license-gated, and connects to a Control4 system entirely over the local
network. There is no account, no activation, and no cloud check-in — a freshly
flashed unit boots straight to a working keypad.

### 1. Flash the firmware

**ESP32 boards** (see [`docs/HARDWARE.md`](docs/HARDWARE.md) for which board is
which):

```sh
cd firmware-idf
./board.sh ws43 flash monitor    # or: nano | poe | matrix
```

**Control4 T3 panel** — build and flash the Linux image onto a panel you own; you
supply its own kernel and a couple of tools. Full procedure:
[`firmware-linux-t3/README.md`](firmware-linux-t3/README.md), with the teardown,
access method, and variants in [`reference/t3-control4/`](reference/t3-control4/).

On boot the device runs the protocol server on `:6700` and announces itself over
**SDDP**, so a Control4 Director on the same network discovers it automatically.

### 2. Add the driver in Composer Pro

_Tested with **Control4 OS 4.1**._

```sh
cd driver-keypad && ./build.sh   # -> NuVoxelKeypad.c4z, copied to ~/Documents/Control4/Drivers
```

Then in **Composer Pro**: the keypad advertises over SDDP, so add it from
discovered devices — or **System Design → Search → Add Driver**, place it in the
keypad's room, and bind its **Media Keypad Network** connection to the device.
That is the whole connection: the driver dials the device's `:6700`, reads the
room's now-playing state, and relays transport / volume / source. See
[`driver-keypad/README.md`](driver-keypad/README.md).

For the SIP intercom endpoint, also build `driver-intercom` (it needs Control4
SDK files — see [`driver-intercom/README.md`](driver-intercom/README.md)).

### Updating firmware

The open build does not auto-update from a cloud. Instead, on the panel go to
**Settings → Check for update**: it lists the assets published on this project's
[GitHub Releases](https://github.com/nuvoxel/MMKeypad/releases) for the image that
board runs, and applies the one you pick (the panel downloads it and restarts).
This works on the T3 too — its asset is a `t3-bundle` tar rather than an app
image. Local **USB flashing** (`./board.sh <board> flash`, or the T3 flash
tooling) is the fallback if a panel has no network route, and is how a T3 gets
its first image. See [OTA.md](OTA.md).

## What is not in this repository

The project is fully open and self-contained — it depends on no online service.
The only things it can't ship are third-party materials that aren't ours to
redistribute:

- **Control4's own SDK material.** The DriverWorks intercom proxy templates that
  `driver-intercom` builds against are Copyright Control4 Corporation and are not
  redistributable. You supply them from the SDK.
- **Control4-proprietary binaries.** The teardown and RE notes are published
  (see [`reference/t3-control4/`](reference/t3-control4/) and
  [`reference/control4/`](reference/control4/)), but the extracted Control4
  firmware images, APKs, and `/system` contents are not redistributed — supply
  those from a unit you own.
- **The PoE backbox board's design files.** They are in their own repository,
  [nuvoxel/poe-backbox](https://github.com/nuvoxel/poe-backbox). The enclosure
  for it and the mechanical reference are in [`hardware/`](hardware/).
- **Our Director access details.** The RE notes reference an internal helper for
  driving a Director over SOAP and SSH. What was sent and what came back is
  documented; how we reach that particular box is not.

## Secret scanning

Every push and pull request runs gitleaks and detect-secrets over the repository, and trivy for known-vulnerable dependencies (`.github/workflows/security.yml`). Run the same secret checks before each commit with `pre-commit install` (see `.pre-commit-config.yaml`). Known false positives, such as the test keys, are listed in `.gitleaksignore` and `.secrets.baseline`.

## Community

- Questions and help with a build: [Discussions](https://github.com/nuvoxel/MMKeypad/discussions)
- Chat: the [NuVoxel Discord](https://discord.gg/w3x7DFJuhD)
- The project's page, with the parts list and the enclosure: [MMKeypad on NuVoxel](https://nuvoxel.com/projects/mmkeypad-in-wall-touchscreen-keypad-for-control4)
- Contributing: [CONTRIBUTING.md](CONTRIBUTING.md). Security reports: [SECURITY.md](SECURITY.md)

## Licensing

Licensed under the Apache License, Version 2.0. See [LICENSE](LICENSE) for the
full text and [NOTICE](NOTICE) for third-party attributions.

You may use, modify, and redistribute this — including commercially — provided
you keep the license and NOTICE, state your changes, and do not use the project's
trademarks. Apache 2.0 also grants you a patent license from contributors.

Note that some components the build *fetches* are copyleft. In particular, a
built Linux image contains **BusyBox (GPL-2.0)**; distributing that image carries
GPL source-availability obligations that are yours to meet, not this project's.
See [NOTICE](NOTICE).

The T3 file attached to this project's releases (`mmk-t3-<version>.tar`) is not
such an image. It holds this project's app, its init overlay and a small
`meta.json`, and nothing else (`make bundle` in
[`firmware-linux-t3/Makefile`](firmware-linux-t3/Makefile)); it carries no
BusyBox and no kernel.

Contributions are accepted under the same license (Apache 2.0 §5).

---

Control4, Composer, DriverWorks, and Navigator are trademarks of their respective
owners. This project is not affiliated with, endorsed by, or supported by
Control4, Snap One, or Resideo.
