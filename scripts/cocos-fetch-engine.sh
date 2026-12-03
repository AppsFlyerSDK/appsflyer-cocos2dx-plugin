#!/usr/bin/env bash
# Fetch cocos2d-x 4.0 engine tree when missing (CI / smoke / E2E).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
COCOS_DIR="${ROOT}/cocos2d"

apply_cocos_ci_patches() {
  "${ROOT}/scripts/patch-cocos-android-for-agp8.sh"
  "${ROOT}/scripts/patch-cocos-ios-iconv.sh"
  "${ROOT}/scripts/patch-cocos-ios-audiocache.sh"
}

if [[ -d "${COCOS_DIR}/cocos" ]]; then
  echo "cocos2d already present at ${COCOS_DIR}"
  "${ROOT}/scripts/cocos-download-external-deps.sh"
  apply_cocos_ci_patches
  exit 0
fi

echo "Cloning cocos2d-x 4.0 into ${COCOS_DIR}..."
git clone --depth 1 --branch cocos2d-x-4.0 https://github.com/cocos2d/cocos2d-x.git "${COCOS_DIR}"

"${ROOT}/scripts/cocos-download-external-deps.sh"

if [[ -d "${COCOS_DIR}/cocos" ]]; then
  "${ROOT}/scripts/patch-cocos-android-for-agp8.sh"
  "${ROOT}/scripts/patch-cocos-ios-iconv.sh"
  "${ROOT}/scripts/patch-cocos-ios-audiocache.sh"
fi