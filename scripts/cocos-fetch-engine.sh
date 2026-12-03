#!/usr/bin/env bash
# Fetch cocos2d-x 4.0 engine tree when missing (CI / smoke / E2E).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
COCOS_DIR="${ROOT}/cocos2d"

if [[ -d "${COCOS_DIR}/cocos" ]]; then
  echo "cocos2d already present at ${COCOS_DIR}"
  "${ROOT}/scripts/patch-cocos-android-for-agp8.sh"
  exit 0
fi

echo "Cloning cocos2d-x 4.0 into ${COCOS_DIR}..."
git clone --depth 1 --branch cocos2d-x-4.0 https://github.com/cocos2d/cocos2d-x.git "${COCOS_DIR}"

if [[ -f "${COCOS_DIR}/download-deps.py" ]]; then
  python3 "${COCOS_DIR}/download-deps.py" || python "${COCOS_DIR}/download-deps.py"
fi

if [[ -d "${COCOS_DIR}/cocos" ]]; then
  "${ROOT}/scripts/patch-cocos-android-for-agp8.sh"
fi