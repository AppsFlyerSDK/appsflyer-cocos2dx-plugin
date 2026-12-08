#!/usr/bin/env bash
# Strip -rcN from version surfaces after rc-smoke/github is green.
# Usage: ./scripts/rc-promote-strip-rc.sh <X.Y.Z>
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PROMOTED="${1:?production version X.Y.Z}"

PV_JSON="${ROOT}/version/plugin-version.json"
CURRENT="$(jq -r '.pluginVersion' "$PV_JSON")"
if [[ "$CURRENT" =~ ^([0-9]+\.[0-9]+\.[0-9]+)-rc[0-9]+$ ]]; then
  : # expected
elif [[ "$CURRENT" == "$PROMOTED" ]]; then
  echo "Already at $PROMOTED"
  exit 0
else
  echo "::error::Cannot promote from $CURRENT to $PROMOTED"
  exit 1
fi

IOS_RPC="$(jq -r '.iosRpcVersion' "$PV_JSON")"
IOS_FW="$(jq -r '.iosFrameworkVersion' "$PV_JSON")"
AND_BOM="$(jq -r '.androidSdkBomVersion' "$PV_JSON")"
AND_RPC="$(jq -r '.androidRpcVersion // empty' "$PV_JSON")"
if [[ -z "$AND_RPC" || "$AND_RPC" == "null" ]]; then AND_RPC="none"; fi

./scripts/update-plugin-versions.sh "$PROMOTED" "$IOS_RPC" "$IOS_FW" "$AND_BOM" "$AND_RPC"

CHANGELOG="${ROOT}/CHANGELOG.md"
if [[ -f "$CHANGELOG" ]]; then
  if grep -qF "## ${CURRENT}" "$CHANGELOG"; then
    sed -i.bak "s/^## ${CURRENT}$/## ${PROMOTED}/" "$CHANGELOG"
    rm -f "${CHANGELOG}.bak"
  elif grep -q '^## Unreleased (SDK 7)' "$CHANGELOG"; then
    sed -i.bak "s/^## Unreleased (SDK 7)/## ${PROMOTED}/" "$CHANGELOG"
    rm -f "${CHANGELOG}.bak"
  fi
fi

echo "Promoted $CURRENT -> $PROMOTED"