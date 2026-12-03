#!/usr/bin/env bash
# Build smoke tree under examples/qa-smoke-cocos/plugin (git-pinned RC).
# Usage: PLUGIN_GIT_REF=vX.Y.Z-rcN ./scripts/cocos-build-smoke.sh android|ios
set -euo pipefail

PLATFORM="${1:?android|ios}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SMOKE_ROOT="${ROOT}/examples/qa-smoke-cocos"
PLUGIN_DIR="${SMOKE_ROOT}/plugin"
REF="${PLUGIN_GIT_REF:?set PLUGIN_GIT_REF=vX.Y.Z-rcN}"

RSYNC_EXCLUDES=(
  --exclude cocos2d
  --exclude build-device
  --exclude build-sim
  --exclude build-sim-x86
  --exclude build-ios-rpc
  --exclude build-ci-ios
  --exclude build-mac
  --exclude examples/qa-smoke-cocos
  --exclude .git
)

rm -rf "${PLUGIN_DIR}"
mkdir -p "${PLUGIN_DIR}"

if git -C "${ROOT}" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  if git -C "${ROOT}" remote get-url origin >/dev/null 2>&1; then
    git -C "${ROOT}" fetch origin "refs/tags/${REF}:refs/tags/${REF}" --depth=1 2>/dev/null \
      || git -C "${ROOT}" fetch origin "tag" "${REF}" --depth=1 2>/dev/null \
      || true
  fi
fi

if git -C "${ROOT}" rev-parse "refs/tags/${REF}" >/dev/null 2>&1; then
  git -C "${ROOT}" archive "refs/tags/${REF}" | tar -xC "${PLUGIN_DIR}"
else
  echo "::notice::Tag ${REF} not found; rsync from current tree (local dry-run only)."
  rsync -a --delete "${RSYNC_EXCLUDES[@]}" "${ROOT}/" "${PLUGIN_DIR}/"
fi

cd "${PLUGIN_DIR}"
chmod +x scripts/*.sh 2>/dev/null || true
./scripts/cocos-build-e2e.sh "$PLATFORM"