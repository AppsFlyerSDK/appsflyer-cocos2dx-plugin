#!/usr/bin/env bash
# Bump Cocos plugin + native pins for RC-PREP (called from rc-release.yml).
#
# Usage:
#   ./scripts/update-plugin-versions.sh <plugin_version> <ios_rpc> <ios_framework> <android_bom> [android_rpc]
#
# android_rpc omitted or "none" → Gradle keeps BOM-managed bridge pin in version JSON as recorded value.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PLUGIN="${1:?plugin version}"
IOS_RPC="${2:?ios rpc version}"
IOS_FW="${3:?ios framework version}"
AND_BOM="${4:?android bom version}"
AND_RPC="${5:-}"

if ! command -v jq >/dev/null 2>&1; then
  echo "::error::jq required"
  exit 1
fi

SCHEMA_VER="$(jq -r '.rpcSchemaVersion // "1.3.0"' version/plugin-version.json)"

if [[ -n "$AND_RPC" && "$AND_RPC" != "none" ]]; then
  jq -n \
    --arg plugin "$PLUGIN" \
    --arg iosRpc "$IOS_RPC" \
    --arg iosFw "$IOS_FW" \
    --arg andBom "$AND_BOM" \
    --arg schema "$SCHEMA_VER" \
    --arg andRpc "$AND_RPC" \
    '{plugin:"cocos2dx", pluginVersion:$plugin, iosRpcVersion:$iosRpc, iosFrameworkVersion:$iosFw, androidSdkBomVersion:$andBom, androidRpcVersion:$andRpc, rpcSchemaVersion:$schema}' \
    > version/plugin-version.json
else
  jq -n \
    --arg plugin "$PLUGIN" \
    --arg iosRpc "$IOS_RPC" \
    --arg iosFw "$IOS_FW" \
    --arg andBom "$AND_BOM" \
    --arg schema "$SCHEMA_VER" \
    '{plugin:"cocos2dx", pluginVersion:$plugin, iosRpcVersion:$iosRpc, iosFrameworkVersion:$iosFw, androidSdkBomVersion:$andBom, androidRpcVersion:null, rpcSchemaVersion:$schema}' \
    > version/plugin-version.json
fi

jq --arg rpc "$IOS_RPC" --arg fw "$IOS_FW" \
  '.appsflyerAppleRpc = $rpc | .appsflyerFrameworkStatic = $fw' \
  version/ios-spm-versions.json > version/ios-spm-versions.json.tmp
mv version/ios-spm-versions.json.tmp version/ios-spm-versions.json

jq --arg bom "$AND_BOM" --arg bridge "${AND_RPC:-$(jq -r '.appsflyerAndroidPluginBridge' version/android-sdk-versions.json)}" \
  '.appsflyerAndroidSdkBom = $bom | .appsflyerAndroidPluginBridge = $bridge' \
  version/android-sdk-versions.json > version/android-sdk-versions.json.tmp
mv version/android-sdk-versions.json.tmp version/android-sdk-versions.json

GRADLE=proj.android-studio/app/build.gradle
sed -i.bak -E "s/platform\\('com\\.appsflyer:af-android-sdk-bom:[^']+'\\)/platform('com.appsflyer:af-android-sdk-bom:${AND_BOM}')/" "$GRADLE"
if [[ -n "$AND_RPC" && "$AND_RPC" != "none" ]]; then
  sed -i.bak -E "s/implementation 'com\\.appsflyer:af-android-plugin-bridge:[^']+'/implementation 'com.appsflyer:af-android-plugin-bridge:${AND_RPC}'/" "$GRADLE"
fi
rm -f "${GRADLE}.bak"

echo "$SCHEMA_VER" > schema/rpc-schema.version

META=Classes/AppsFlyer/generated/AppsFlyerPluginMetadata.generated.h
if [[ -f "$META" ]]; then
  sed -i.bak -E "s/(kAppsFlyerPluginVersion\[\][[:space:]]*=[[:space:]]*\")[^\"]+\"/\1${PLUGIN}\"/" "$META"
  rm -f "${META}.bak"
fi

if [[ -x "${ROOT}/tools/af-schema-compiler/build/af-schema-compiler" ]]; then
  "${ROOT}/scripts/codegen/run.sh" || true
fi

echo "Updated versions to plugin=$PLUGIN iosRpc=$IOS_RPC androidBom=$AND_BOM"