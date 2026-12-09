#!/usr/bin/env bash
# Build sample app for E2E (plugin source on current ref).
# Usage: ./scripts/cocos-build-e2e.sh android|ios
set -euo pipefail

PLATFORM="${1:?android|ios}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

# cocos2d-x 4.0 ships Android prebuilts (Box2D, etc.) for arm64-v8a / armeabi-v7a / x86 only — not x86_64.
cocos_default_android_abi() {
  if [[ -n "${PROP_APP_ABI:-}" ]]; then
    printf '%s\n' "$PROP_APP_ABI"
    return
  fi
  case "$(uname -s)" in
    Linux) printf 'x86\n' ;; # GitHub ubuntu + reactivecircus x86 AVD
    Darwin)
      if [[ "$(uname -m)" == "arm64" ]]; then
        printf 'arm64-v8a\n'
      else
        printf 'x86\n'
      fi
      ;;
    *) printf 'arm64-v8a\n' ;;
  esac
}

chmod +x scripts/*.sh 2>/dev/null || true
./scripts/cocos-fetch-engine.sh
./scripts/cocos-prepare-qa-env.sh

case "$PLATFORM" in
  android)
  ./scripts/cocos-fetch-engine.sh
  ANDROID_ABI="$(cocos_default_android_abi)"
  echo "Android ABI: ${ANDROID_ABI} (override with PROP_APP_ABI=…; must match a booted emulator)"
  cd "${ROOT}/proj.android-studio"
  ./gradlew -PPROP_APP_ABI="${ANDROID_ABI}" :AppsFlyerCocos2dX:assembleDebug
  ;;
  ios)
    BUILD_DIR="${ROOT}/build-sim"
    # cocos2d-x 4.0 prebuilt/ios arm64 slices are iphoneos (device), not iphonesimulator.
    # On Apple Silicon, default to x86_64 simulator (Rosetta) so E2E links cleanly.
    IOS_SIM_ARCH="${PROP_IOS_SIM_ARCH:-x86_64}"
    echo "iOS Simulator arch: ${IOS_SIM_ARCH} (override with PROP_IOS_SIM_ARCH=…)"
    cmake -B "${BUILD_DIR}" -GXcode \
      -DCMAKE_SYSTEM_NAME=iOS \
      -DCMAKE_OSX_SYSROOT=iphonesimulator \
      -DCMAKE_OSX_ARCHITECTURES="${IOS_SIM_ARCH}" \
      -DCMAKE_OSX_DEPLOYMENT_TARGET=15.6
    "${ROOT}/scripts/setup-ios-spm.sh" "${BUILD_DIR}"
    DERIVED="${BUILD_DIR}/DerivedData"
    mkdir -p "${DERIVED}"
    xcodebuild -project "${BUILD_DIR}/AppsFlyerCocos2dX.xcodeproj" \
      -scheme AppsFlyerCocos2dX \
      -configuration Debug \
      -sdk iphonesimulator \
      -destination 'generic/platform=iOS Simulator' \
      -derivedDataPath "${DERIVED}" \
      -clonedSourcePackagesDirPath "${BUILD_DIR}/SourcePackages" \
      CODE_SIGNING_ALLOWED=NO
    ;;
  *)
    echo "Unknown platform $PLATFORM"
    exit 1
    ;;
esac