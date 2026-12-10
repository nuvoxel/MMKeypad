#!/usr/bin/env bash
# Every SKU, every release -- checked, not just documented. A release missing
# one asset silently leaves that SKU with nothing to install (the on-screen
# picker just lists none), which already happened for real on v2026.09.06.001.
#
# Usage: tools/verify-release.sh <tag>     e.g. tools/verify-release.sh v2026.09.06.002
set -euo pipefail

tag="${1:?usage: verify-release.sh <tag>}"
repo="nuvoxel/MMKeypad"
ver="${tag#v}"

expected=(
  "mmk-poe-${ver}.bin"
  "mmk-nano-${ver}.bin"
  "mmk-ws43-${ver}.bin"
  "mmk-t3-${ver}.tar"
  # The keypad driver package. Its filename is fixed (Control4 identifies a driver
  # by it -- see driver-keypad/build.sh), so it carries no version; the version is
  # stamped inside. NuVoxelKeypadIntercom.c4z is deliberately NOT published: it
  # packages Control4's SDK templates, which are not ours to distribute.
  "NuVoxelKeypad.c4z"
  # nv_update's release manifest and its signature (firmware from 2026.12 reads
  # these first; see OTA.md). Checked below with nv-release when it is available.
  "manifest.json"
  "manifest.json.sig"
)

assets="$(gh release view "$tag" --repo "$repo" --json assets --jq '.assets[].name')"

missing=()
for name in "${expected[@]}"; do
  if ! grep -qxF "$name" <<<"$assets"; then
    missing+=("$name")
  fi
done

if [ "${#missing[@]}" -gt 0 ]; then
  echo "verify-release: $tag is missing ${#missing[@]} asset(s):" >&2
  for name in "${missing[@]}"; do
    echo "  - $name" >&2
  done
  exit 1
fi

echo "verify-release: $tag has all ${#expected[@]} expected assets"

# The manifest's hashes, sizes and signature, against the published files.
nvr="${NV_RELEASE:-$HOME/git/nv-update/tools/nv-release}"
pub="${NV_RELEASE_PUBKEY:-$(dirname "$0")/../firmware-idf/main/release_key.pem}"
if [ -x "$nvr" ]; then
  tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
  gh release download "$tag" --repo "$repo" --dir "$tmp" \
    --pattern 'manifest.json' --pattern 'manifest.json.sig' \
    --pattern 'mmk-poe-*.bin' --pattern 'mmk-nano-*.bin' --pattern 'mmk-ws43-*.bin'
  if [ -f "$pub" ]; then "$nvr" verify --pubkey "$pub" "$tmp"; else "$nvr" verify "$tmp"; fi
else
  echo "verify-release: nv-release not found ($nvr); manifest not checked" >&2
fi
