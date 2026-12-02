#!/usr/bin/env bash
# Build smoke tree under examples/qa-smoke-cocos/plugin (git-pinned RC).
# Usage: PLUGIN_GIT_REF=vX.Y.Z-rcN ./scripts/cocos-build-smoke.sh android|ios
set -euo pipefail

PLATFORM="${1:?android|ios}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SMOKE_ROOT="${ROOT}/examples/qa-smoke-cocos"
PLUGIN_DIR="${SMOKE_ROOT}/plugin"
REF="${PLUGIN_GIT_REF:?set PLUGIN_GIT_REF=vX.Y.Z-rcN}"

mkdir -p "${PLUGIN_DIR}"
rm -rf "${PLUGIN_DIR:?}"/*
if git -C "${ROOT}" rev-parse "refs/tags/${REF}" >/dev/null 2>&1; then
  git -C "${ROOT}" archive "refs/tags/${REF}" | tar -xC "${PLUGIN_DIR}"
else
  rsync -a --delete \
    --exclude cocos2d --exclude build-device --exclude build-sim --exclude build-ci-ios --exclude .git \
    "${ROOT}/" "${PLUGIN_DIR}/"
fi

cd "${PLUGIN_DIR}"
./scripts/cocos-build-e2e.sh "$PLATFORM"