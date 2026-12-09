# QA smoke shell (Cocos2d-x)

This directory is **not** populated with plugin source in git. CI checks out release tag `vX.Y.Z-rcN` into `plugin/` at smoke time (`rc-smoke.yml`).

Local dry-run:

```bash
export PLUGIN_GIT_REF=v7.0.0-rc1
cp .af-e2e/env.example .env    # edit DEV_KEY / APP_ID, or export ENV_FILE=...
./scripts/cocos-prepare-qa-env.sh
./scripts/cocos-build-smoke.sh android
./scripts/af-scenario-runner.sh --platform android --plan .af-smoke/rc-test-plan.json
```

See [`docs/QA-E2E.md`](../../docs/QA-E2E.md) for credentials bundling (`af-qa.env`), emulator ABI, and deep-link setup.