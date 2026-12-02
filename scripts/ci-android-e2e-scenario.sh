#!/usr/bin/env bash
# Single bash entry for android-emulator-runner (Cordova pattern).
set -euo pipefail

cd "${GITHUB_WORKSPACE:?}"
chmod +x scripts/*.sh

./scripts/cocos-prepare-qa-env.sh
./scripts/check-emulator-dns.sh

if [[ -n "${SCENARIO_PHASE:-}" ]]; then
  ./scripts/af-scenario-runner.sh --platform android --plan .af-e2e/test-plan.json --phase "${SCENARIO_PHASE}" --verbose \
    || ./scripts/dump-android-logs.sh
else
  ./scripts/af-scenario-runner.sh --platform android --plan .af-e2e/test-plan.json --verbose \
    || ./scripts/dump-android-logs.sh
fi