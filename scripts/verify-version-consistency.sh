#!/usr/bin/env bash
# Assert every version pin in the repo matches version/plugin-version.json
# (not a check that iOS RPC == framework or Android BOM == bridge).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PV_JSON="${ROOT}/version/plugin-version.json"
if [[ ! -f "$PV_JSON" ]]; then
  echo "::error::Missing $PV_JSON"
  exit 1
fi

if ! command -v jq >/dev/null 2>&1; then
  echo "::error::jq is required"
  exit 1
fi

PLUGIN="$(jq -r '.pluginVersion // empty' "$PV_JSON")"
IOS_RPC="$(jq -r '.iosRpcVersion // empty' "$PV_JSON")"
IOS_FW="$(jq -r '.iosFrameworkVersion // empty' "$PV_JSON")"
AND_BOM="$(jq -r '.androidSdkBomVersion // empty' "$PV_JSON")"
AND_RPC="$(jq -r '.androidRpcVersion // empty' "$PV_JSON")"
SCHEMA_VER="$(jq -r '.rpcSchemaVersion // empty' "$PV_JSON")"

if [[ -z "$PLUGIN" || -z "$IOS_RPC" || -z "$IOS_FW" || -z "$AND_BOM" || -z "$SCHEMA_VER" ]]; then
  echo "::error::plugin-version.json missing required fields"
  exit 1
fi

fail=0
check() {
  local label="$1" expected="$2" actual="$3"
  if [[ "$actual" != "$expected" ]]; then
    echo "::error::$label: expected '$expected', got '$actual'"
    fail=1
  else
    echo "ok  $label: $actual"
  fi
}

META="${ROOT}/Classes/AppsFlyer/generated/AppsFlyerPluginMetadata.generated.h"
if [[ -f "$META" ]]; then
  actual=$(sed -nE 's/.*kAppsFlyerPluginVersion\[\][[:space:]]*=[[:space:]]*"([^"]+)".*/\1/p' "$META" | head -1)
  check "AppsFlyerPluginMetadata" "$PLUGIN" "$actual"
fi

IOS_SPM="${ROOT}/version/ios-spm-versions.json"
check "ios-spm appsflyerAppleRpc" "$IOS_RPC" "$(jq -r '.appsflyerAppleRpc' "$IOS_SPM")"
check "ios-spm appsflyerFrameworkStatic" "$IOS_FW" "$(jq -r '.appsflyerFrameworkStatic' "$IOS_SPM")"

AND_JSON="${ROOT}/version/android-sdk-versions.json"
AND_JSON_BRIDGE="$(jq -r '.appsflyerAndroidPluginBridge' "$AND_JSON")"
check "android-sdk BOM" "$AND_BOM" "$(jq -r '.appsflyerAndroidSdkBom' "$AND_JSON")"
if [[ "$AND_RPC" != "null" && -n "$AND_RPC" ]]; then
  check "android-sdk bridge" "$AND_RPC" "$AND_JSON_BRIDGE"
fi

SCHEMA_PIN="${ROOT}/schema/rpc-schema.version"
if [[ -f "$SCHEMA_PIN" ]]; then
  actual=$(tr -d '[:space:]' < "$SCHEMA_PIN")
  check "schema/rpc-schema.version" "$SCHEMA_VER" "$actual"
fi

SCHEMA_JSON="${ROOT}/schema/appsflyer-plugins-rpc-schema.json"
if [[ -f "$SCHEMA_JSON" ]]; then
  actual=$(jq -r '.schemaVersion // empty' "$SCHEMA_JSON")
  check "committed schema schemaVersion" "$SCHEMA_VER" "$actual"
fi

GRADLE="${ROOT}/proj.android-studio/app/build.gradle"
bom_line=$(grep -E "af-android-sdk-bom:" "$GRADLE" | head -1 || true)
if [[ -n "$bom_line" ]]; then
  actual=$(echo "$bom_line" | sed -nE "s/.*af-android-sdk-bom:([^']+)'.*/\1/p")
  check "Gradle BOM" "$AND_BOM" "$actual"
fi

bridge_line=$(grep -E "af-android-plugin-bridge" "$GRADLE" | head -1 || true)
if [[ -n "$bridge_line" ]]; then
  actual=$(echo "$bridge_line" | sed -nE "s/.*af-android-plugin-bridge:([^']+)'.*/\1/p")
  expected_bridge="$AND_RPC"
  if [[ "$expected_bridge" == "null" || -z "$expected_bridge" ]]; then
    expected_bridge="$AND_JSON_BRIDGE"
  fi
  check "Gradle bridge" "$expected_bridge" "$actual"
fi

CHANGELOG="${ROOT}/CHANGELOG.md"
if [[ "$PLUGIN" =~ -rc[0-9]+$ ]]; then
  if ! head -40 "$CHANGELOG" | grep -qE "^##[[:space:]]+${PLUGIN//./\\.}"; then
    echo "::warning::CHANGELOG.md: no heading for $PLUGIN in first 40 lines"
  fi
elif [[ -f "$CHANGELOG" ]]; then
  if ! head -40 "$CHANGELOG" | grep -qE "^##[[:space:]]+${PLUGIN//./\\.}"; then
    echo "::warning::CHANGELOG.md: no ## $PLUGIN section in first 40 lines (add before GA release)"
  fi
fi

if [[ "$fail" -ne 0 ]]; then
  exit 1
fi
echo "All version surfaces match plugin-version.json ($PLUGIN)"