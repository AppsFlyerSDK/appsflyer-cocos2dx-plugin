#!/usr/bin/env bash
# Android RC smoke — one script line for android-emulator-runner (Cordova pattern).
set -euo pipefail

cd "${GITHUB_WORKSPACE:?}"
chmod +x scripts/*.sh

export PLUGIN_GIT_REF="v${SMOKE_PLUGIN_VERSION:?}"
export PROP_APP_ABI=x86

./scripts/cocos-prepare-qa-env.sh
./scripts/check-emulator-dns.sh

./scripts/cocos-build-smoke.sh android
./scripts/af-scenario-runner.sh --platform android --plan .af-smoke/rc-test-plan.json --verbose \
  || ./scripts/dump-android-logs.sh