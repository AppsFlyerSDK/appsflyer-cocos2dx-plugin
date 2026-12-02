#!/usr/bin/env bash
# Print af-android-plugin-bridge version aligned with a BOM (metadata for CHANGELOG / JSON).
# Usage: ./scripts/resolve-android-rpc-from-bom.sh <bom_version>
set -euo pipefail

BOM="${1:?bom version}"
# Best-effort: read bridge from version/android-sdk-versions.json when BOM matches plugin pins.
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
jq -r --arg bom "$BOM" '
  if .appsflyerAndroidSdkBom == $bom then .appsflyerAndroidPluginBridge else empty end
' "${ROOT}/version/android-sdk-versions.json"