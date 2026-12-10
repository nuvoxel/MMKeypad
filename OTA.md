# MMKeypad firmware updates

The open firmware talks to no online service, so there is no cloud check-in or
auto-update policy: GitHub Releases is the only source, and nothing installs
unless someone asks. Firmware reaches a device three ways:

1. **On-screen, from GitHub Releases** — the primary path, on every board
   including the T3.
2. **USB flashing** — the fallback, and how you flash the very first image.
3. **From source** — always available, and still how a T3 gets its first image.

## On-screen updater

On the panel: **Settings → Check for update**. The keypad queries this project's
GitHub Releases, lists the assets published for **the image it runs**
(`device_fw_image_id()` → `mmk-poe` / `mmk-nano` / `mmk-ws43` / `mmk-t3`), and installs the one you pick — it downloads the asset over HTTPS, writes it to the inactive
OTA partition (through nv_update, checked against the release manifest; see below), and restarts into it. The running version is
marked *installed* in the list.

Implementation: [`firmware-idf/main/fwupdate.c`](firmware-idf/main/fwupdate.c)
(GitHub Releases client + apply) and the picker overlay in
[`firmware-idf/main/ui.c`](firmware-idf/main/ui.c). The release list comes from
the releases **Atom feed** on github.com, and each asset URL is built from the
tag by convention; the REST API is only a fallback:

```
GET https://github.com/nuvoxel/MMKeypad/releases.atom          (primary)
GET https://api.github.com/repos/nuvoxel/MMKeypad/releases      (fallback)
asset URL:   https://github.com/nuvoxel/MMKeypad/releases/download/<tag>/<sku>-<version><ext>
asset name:  <sku>-<version>.bin      e.g.  mmk-ws43-2026.08.24.001.bin
```

The feed, not the API, because the API is what panels kept failing on:
unauthenticated it allows 60 requests an hour per egress IP, shared by every
panel and everything else on the LAN, and answers 403 when that runs out. The
feed is served like a web page (no limit, ~10KB) but lists no assets, which is
why the asset name convention below is load-bearing and why
`tools/verify-release.sh` is mandatory: a release missing a SKU's asset still
shows up in that SKU's picker, and fails at download instead.

## Release manifest and signature (firmware from 2026.12)

Every release from 2026.12 on also carries `manifest.json` and
`manifest.json.sig`, made by NuVoxel's shared updater tooling
([nv-update](https://github.com/nuvoxel/nv-update), `tools/nv-release`). The
manifest lists each image with its sha256 and size; the signature is ECDSA P-256
over the manifest's exact bytes, with NuVoxel's release key
(`firmware-idf/main/release_key.h`, `.pem`).

Firmware that has nv_update (`firmware-idf/main/nv_ota_open.c`) installs a
picked release like this: read that tag's `manifest.json` and signature, log the
release as *official* or *unofficial* (it never refuses an unsigned one: a fork's
build or your own still installs), then stream the image into the spare slot,
checking its sha256 as it arrives. A release with **no** manifest (everything
before 2026.12) installs the old way, so picking an old version to roll back keeps
working. The list in the picker still comes from the feed, as above.

## Publishing a release

Build the image for each SKU and attach them to a GitHub Release named for the
version. The asset name is load-bearing (the on-screen picker filters by
`<sku>-` prefix and detects the installed version from the version substring).

```sh
cd firmware-idf
VER=2026.08.24.001
for b in poe nano ws43; do MMK_RELEASE=1 ./board.sh $b build; done

# The T3 is a SEPARATE tree and a different artifact — easy to forget, and a
# release without it silently leaves every T3 with nothing to install (its
# updater filters for "mmk-t3-*.tar" and simply lists none).
cd ../firmware-linux-t3/lvgl-app && make && cd .. && make bundle
#   -> build/mmk-t3-$VER.tar

# The keypad driver rides along, so an install can get the driver that matches the
# firmware from the same page. Fixed filename (Control4 identifies the driver by
# it); the version is stamped inside. The intercom driver is NOT published -- it
# packages Control4's SDK templates.
(cd ../driver-keypad && ./build.sh)   # -> NuVoxelKeypad.c4z

# Manifest + signature for the ESP images (names them mmk-<sku>-$VER.bin). The
# private key never leaves the maintainer's machine. No factory images: an old
# panel's API fallback matches any "mmk-<sku>-*.bin" and could pick one.
NVR=~/git/nv-update/tools/nv-release
$NVR make --out dist --name "MMKeypad" --version $VER \
  --build image=mmk-poe,chip=ESP32-P4,ota=build.poe.rel/mmkeypad_idf.bin \
  --build image=mmk-nano,chip=ESP32-P4,ota=build.nano.rel/mmkeypad_idf.bin \
  --build image=mmk-ws43,chip=ESP32-P4,ota=build.ws43.rel/mmkeypad_idf.bin
$NVR sign --key ~/.nuvoxel/release-key/private.pem dist
$NVR verify --pubkey main/release_key.pem dist

gh release create v$VER --repo nuvoxel/MMKeypad --target main \
  dist/* ../firmware-linux-t3/build/mmk-t3-$VER.tar ../driver-keypad/NuVoxelKeypad.c4z

tools/verify-release.sh v$VER   # mandatory -- fails loudly if any SKU or the manifest is missing
```

**Keep at most ~10 releases published.** Panels on firmware older than
2026.09.15 (before 67bb619) still ask the REST API for 30 releases into a 128KB
buffer, at roughly 10KB per release, and silently see nothing once the list grows
past that: on 2026-09-22 three WS43s on 09.11/09.14 builds ignored every
`Update Firmware` until the list was cut from 20 to 10. Convert old releases to
**drafts** (`gh release edit vX --draft`), which hides them from the API and the
feed without deleting anything and is reversible; do not delete them. Firmware
from 2026.09.22.003 on reads the feed and is not affected.

**Every SKU, every release.** (The lcdwiki 2.8" `mmk-s3` image was retired in
2026.09.18 -- the shared UI needs a short side of at least 480px -- so releases
from then on carry four assets.) All of them share `firmware-idf/version.txt`, so a
partial release leaves some panels unable to see the version their siblings are
reporting — and with the remote trigger below, a project-wide `Update Firmware`
becomes a no-op on exactly the boards you forgot. `tools/verify-release.sh` is
what catches this before someone finds out from a panel instead of the release
log — v2026.09.06.001 shipped without the T3 asset and nothing failed until a
T3 in the field reported "no builds published."

Version scheme is the shared date-based `YYYY.MM.DD.NNN` + `FW`
(`tools/nvversion.sh`); `firmware-idf/version.txt` is what the build stamps as
`fw_version()`, so the device reports exactly what the release tag says.

Integrity/authenticity: the download is TLS-authenticated to `github.com` /
`objects.githubusercontent.com` against the bundled CA roots; the image header and
app descriptor are checked before anything is erased; and for releases with a
manifest, the image must match its sha256 and the manifest's signature says
whether NuVoxel built it. (ESP Secure Boot
is not enabled in the open build.)

## Remote updates (from Control4)

A panel does not need anyone standing at it. The keypad driver's **Update
Firmware** exists in two forms:

- **Actions tab → "Update Firmware (newest)"** — one click, this panel, newest
  release. Does nothing if it is already running it.
- **Programming → Device Specific Command → `UpdateFirmware`** — takes a
  `Version`. Blank means newest; naming one (e.g. `2026.09.06.001`) installs
  exactly that, which is the only way to move *backwards* and therefore the
  rollback path for a bad release.

Both send `{"t":"ota"}` on the `:6700` link ([PROTOCOL.md](PROTOCOL.md)). The
device downloads from GitHub Releases itself over TLS — no firmware crosses the
driver link and the Director is never in the transfer path. It works the same on
every board, T3 included: the T3 just resolves a `.tar` bundle and applies it as
the app/init overlay swap described below, rather than an app image.

Without a `Version` a device will never install an older image, so the blank form
is safe to fire at an entire project.

Two limits worth knowing. The trigger cannot reach firmware that predates it, so
every panel needs one update by USB or on-screen first. And there is no reply on
the link — it is fire-and-forget, and the result shows up as the version in the
next `hello`.

## USB flashing

The fallback, and how a fresh board gets its first image:

```sh
cd firmware-idf
./board.sh ws43 -p /dev/cu.usbmodemXXXX flash monitor   # or poe | nano | matrix
```

## T3 (RK3188 Linux) updates

The T3 updates from Releases like the ESP boards, but its artifact is different:
a **`t3-bundle` tar** (`mmk-t3-<version>.tar`) holding `meta.json`, the app, and
the init overlay — not a flashable app image. The updater accepts `.tar` for this
build and `.bin` for the ESP boards.

Applying it is the persistent app/init **overlay swap** in
[`firmware-linux-t3/platform/nv_ota_t3.c`](firmware-linux-t3/platform/nv_ota_t3.c):
download → sha256 → swap `/data/mmkeypad` + `/data/init.overlay` → reboot, with
crash-loop rollback to the previous binary.

Two things this does **not** cover. The bundle carries the app and init only, so
a change to `boot.img` — kernel, mounts, vendor modules — still needs a full
reflash from source. And a panel has to already be running a build that
understands `.tar` assets before it can see a T3 release at all; earlier builds
filtered for `.bin` and matched on the specific SKU (`mmk-t3-10`) rather than the
shared `mmk-t3` image, so they list nothing. Get to a current build once from
source — see [`firmware-linux-t3/README.md`](firmware-linux-t3/README.md) — and
it is self-updating from then on.
