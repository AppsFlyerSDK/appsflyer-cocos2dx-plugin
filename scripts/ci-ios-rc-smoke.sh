#!/usr/bin/env bash
set -euo pipefail

cd "${GITHUB_WORKSPACE:?}"
chmod +x scripts/*.sh

export PLUGIN_GIT_REF="v${SMOKE_PLUGIN_VERSION:?}"

./scripts/cocos-prepare-qa-env.sh
./scripts/cocos-build-smoke.sh ios
./scripts/af-scenario-runner.sh --platform ios --plan .af-smoke/rc-test-plan.json --verbose