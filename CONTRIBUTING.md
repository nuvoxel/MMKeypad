# Contributing to MMKeypad

Thanks for helping. MMKeypad is maintained by a small team, and the reason it is
open is so that people who use it can carry it further than we can alone.

Everyone taking part is expected to follow the
[code of conduct](CODE_OF_CONDUCT.md).

## Where things go

- **Questions, build logs, ideas** — [Discussions](https://github.com/nuvoxel/MMKeypad/discussions).
  Questions about building one can also go on the project's page,
  [MMKeypad on NuVoxel](https://nuvoxel.com/projects/mmkeypad-in-wall-touchscreen-keypad-for-control4).
- **Bugs** — [Issues](https://github.com/nuvoxel/MMKeypad/issues). Say which board
  (`ws43`, `nano`, `poe`, `matrix`, or T3), the firmware and driver versions, and
  your Control4 OS version.
- **Security problems** — not in public. See [SECURITY.md](SECURITY.md).

## Before you change code

Read [README.md](README.md) for what the project is and [CLAUDE.md](CLAUDE.md) for
the rules that keep it working. The short version:

- **[PROTOCOL.md](PROTOCOL.md) is the contract.** Change the firmware and the
  driver together, and ignore unknown message types instead of erroring.
- **A driver's proxy set is frozen once installed.** Do not add, remove or retype
  a `<proxy>`, and do not remove or rename events, commands or variables.
  Connections may only be added.
- **Do not add polling** against the Director. See
  [docs/DATA-PLANE.md](docs/DATA-PLANE.md).
- **Build ESP32 firmware with `./board.sh <board>`**, never a bare `idf.py build`.
- `firmware-linux-t3/lvgl-app/shared/*` are symlinks into `firmware-idf/main/`.
  Edit the ESP copy.

## What must not be committed

- Control4's DriverWorks SDK templates (`driver-intercom/intercom_proxy/*.lua`).
- Extracted Control4 firmware, APKs or `/system` contents.
- Anything that identifies a real installation: real names, serials, MAC
  addresses, Wi-Fi names, or raw project dumps. Use placeholders.
- Secrets of any kind. Run `pre-commit install` once per checkout; CI runs the
  same gitleaks and detect-secrets checks on every pull request.

## Pull requests

- Keep each pull request to one change, and say what you tested and on which
  hardware. "Builds for all four boards" and "tested on a WS43 against OS 4.1"
  are both useful; say which one it is.
- If you change behavior, update the doc that describes it in the same pull
  request.
- Contributions are accepted under the project's license, Apache 2.0 (§5).
