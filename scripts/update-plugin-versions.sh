#!/usr/bin/env bash
# Bump Cocos plugin + native pins for RC-PREP (called from rc-release.yml).
#
# Usage:
#   ./scripts/update-plugin-versions.sh <plugin_version> <ios_rpc> <ios_framework> <android_bom> [android_rpc]
#
# android_rpc omitted or "none" → resolve af-android-plugin-bridge from the BOM POM.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PLUGIN="${1:?plugin version}"
IOS_RPC="${2:?ios rpc version}"
IOS_FW="${3:?ios framework version}"
AND_BOM="${4:?android bom version}"
AND_RPC_INPUT="${5:-}"

if ! command -v jq >/dev/null 2>&1; then
  echo "::error::jq required"
  exit 1
fi

chmod +x "${ROOT}/scripts/resolve-android-rpc-from-bom.sh" 2>/dev/null || true

if [[ -z "$AND_RPC_INPUT" || "$AND_RPC_INPUT" == "none" ]]; then
  AND_BRIDGE="$("${ROOT}/scripts/resolve-android-rpc-from-bom.sh" "$AND_BOM")"
else
  AND_BRIDGE="$AND_RPC_INPUT"
fi

SCHEMA_VER="$(jq -r '.rpcSchemaVersion // "1.3.0"' version/plugin-version.json)"

jq -n \
  --arg plugin "$PLUGIN" \
  --arg iosRpc "$IOS_RPC" \
  --arg iosFw "$IOS_FW" \
  --arg andBom "$AND_BOM" \
  --arg schema "$SCHEMA_VER" \
  --arg andRpc "$AND_BRIDGE" \
  '{plugin:"cocos2dx", pluginVersion:$plugin, iosRpcVersion:$iosRpc, iosFrameworkVersion:$iosFw, androidSdkBomVersion:$andBom, androidRpcVersion:$andRpc, rpcSchemaVersion:$schema}' \
  > version/plugin-version.json

jq --arg rpc "$IOS_RPC" --arg fw "$IOS_FW" \
  '.appsflyerAppleRpc = $rpc | .appsflyerFrameworkStatic = $fw' \
  version/ios-spm-versions.json > version/ios-spm-versions.json.tmp
mv version/ios-spm-versions.json.tmp version/ios-spm-versions.json

jq --arg bom "$AND_BOM" --arg bridge "$AND_BRIDGE" \
  '.appsflyerAndroidSdkBom = $bom | .appsflyerAndroidPluginBridge = $bridge' \
  version/android-sdk-versions.json > version/android-sdk-versions.json.tmp
mv version/android-sdk-versions.json.tmp version/android-sdk-versions.json

GRADLE=proj.android-studio/app/build.gradle
sed -i.bak -E "s/platform\\('com\\.appsflyer:af-android-sdk-bom:[^']+'\\)/platform('com.appsflyer:af-android-sdk-bom:${AND_BOM}')/" "$GRADLE"
sed -i.bak -E "s/implementation 'com\\.appsflyer:af-android-plugin-bridge:[^']+'/implementation 'com.appsflyer:af-android-plugin-bridge:${AND_BRIDGE}'/" "$GRADLE"
rm -f "${GRADLE}.bak"

echo "$SCHEMA_VER" > schema/rpc-schema.version

META=Classes/AppsFlyer/generated/AppsFlyerPluginMetadata.generated.h
if [[ -f "$META" ]]; then
  sed -i.bak -E "s/(kAppsFlyerPluginVersion\[\][[:space:]]*=[[:space:]]*\")[^\"]+\"/\1${PLUGIN}\"/" "$META"
  rm -f "${META}.bak"
fi

README="${ROOT}/README.md"
if [[ -f "$README" ]]; then
  sed -i.bak -E "s/(Android: \*\*af-android-sdk BOM )[0-9.]+/\1${AND_BOM}/" "$README"
  sed -i.bak -E "s/(\*\*af-android-plugin-bridge )[0-9.]+/\1${AND_BRIDGE}/" "$README"
  sed -i.bak -E "s/(AppsFlyerLib-Static )[0-9.]+/\1${IOS_FW}/" "$README"
  sed -i.bak -E "s/(AppsFlyerFramework )[0-9.]+/\1${IOS_FW}/" "$README"
  sed -i.bak -E "s/(AppsFlyerRPC )[0-9.]+/\1${IOS_RPC}/" "$README"
  rm -f "${README}.bak"
fi

ANDROID_DOC="${ROOT}/docs/Android-README.md"
if [[ -f "$ANDROID_DOC" ]]; then
  sed -i.bak -E "s/(af-android-sdk-bom:)[0-9.]+/\1${AND_BOM}/" "$ANDROID_DOC"
  sed -i.bak -E "s/(af-android-plugin-bridge:)[0-9.]+/\1${AND_BRIDGE}/" "$ANDROID_DOC"
  rm -f "${ANDROID_DOC}.bak"
fi

if [[ "$PLUGIN" =~ ^[0-9]+\.[0-9]+\.[0-9]+-rc[0-9]+$ ]]; then
  python3 - "$PLUGIN" "${ROOT}/CHANGELOG.md" <<'PY'
import pathlib
import re
import sys

plugin, path_s = sys.argv[1:3]
path = pathlib.Path(path_s)
text = path.read_text(encoding="utf-8")
heading = f"## {plugin}"
if heading in text:
    raise SystemExit(0)
if "# Versions" not in text:
    sys.exit("CHANGELOG.md: missing # Versions heading")
block = "# Versions\n"
if not re.search(r"^## Unreleased\s*$", text, re.MULTILINE):
    block += "\n## Unreleased\n"
block += f"\n{heading}\n"
text = text.replace("# Versions\n", block, 1)
path.write_text(text, encoding="utf-8")
print(f"CHANGELOG: inserted {heading}")
PY
fi

if [[ -x "${ROOT}/tools/af-schema-compiler/build/af-schema-compiler" ]]; then
  "${ROOT}/scripts/codegen/run.sh" || true
fi

echo "Updated versions to plugin=$PLUGIN iosRpc=$IOS_RPC iosFw=$IOS_FW androidBom=$AND_BOM bridge=$AND_BRIDGE"