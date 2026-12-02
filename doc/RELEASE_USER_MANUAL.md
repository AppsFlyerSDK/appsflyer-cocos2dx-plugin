# Cocos2d-x plugin — RC release operator manual

Artifacts ship as **GitHub prerelease tags** (`vX.Y.Z-rcN`) and source trees — not npm.

## Stages

| Stage | Workflow | Notes |
| --- | --- | --- |
| RC-PREP | `RC Release` → `prepare-branch` | Cuts `releases/<major>.x.x/<major>.<minor>.x/<version>` |
| RC-CI | `Lint, Test & Build` | `workflow_call` from RC Release |
| RC-E2E | `Android E2E`, `iOS E2E` | `.af-e2e/test-plan.json` on release branch |
| RC-PUBLISH | `RC Release` → `publish-rc` | `gh` prerelease when `dry_run=false` |
| RC-SMOKE | `RC Smoke` | Check-run **`rc-smoke/github`** on release branch HEAD |
| RC-PROMOTE | `Promote Release` | Label **`pass QA ready for deploy`** |
| RC-RELEASE | `Production Release` | Merge PR → production GitHub release on `master` |

Contract reference: [appsflyer-mobile-plugin-tooling `rc-release-contract.md`](https://github.com/AppsFlyerSDK/appsflyer-mobile-plugin-tooling/blob/main/contracts/rc-release-contract.md).

## Dispatch RC Release

Required inputs:

- `base_branch` — default `DELIVERY-132096-sdk7-rpc` until SDK 7 merges to `master`
- `plugin_version` — e.g. `7.0.0-rc1`
- `ios_rpc_version`, `ios_framework_version`, `android_sdk_bom_version`
- `android_rpc_version` — optional strict bridge pin

Rehearsal: `dry_run=true`, `skip_e2e=false` or `skip_e2e=true` only with `dry_run=true`.

## Secrets and CI auth

- **Required for E2E/smoke:** `ENV_FILE` — see [`docs/github-actions-ENV_FILE.md`](../docs/github-actions-ENV_FILE.md).
- **No PAT / `CI_DEV_GITHUB_TOKEN`:** release workflows use the default **`GITHUB_TOKEN`** (`docs/ci-authentication.md`).
- **No `AR_TOKEN` in CI:** schema fetch + codegen are **maintainer-local** only; CI runs committed-schema parity via `verify-schema-codegen.sh`.
- **Optional:** `CI_SLACK_WEBHOOK_URL`, `CI_JIRA_EMAIL`, `CI_JIRA_TOKEN`.

## Local checks

```bash
./scripts/verify-version-consistency.sh
./scripts/run-af-task-tests.sh
cd proj.android-studio && ./gradlew :AppsFlyerCocos2dX:testDebugUnitTest
```

Full device E2E rehearsal (credentials, ABI, deep links): [`docs/QA-E2E.md`](../docs/QA-E2E.md).

## Promote

1. Confirm `Lint, Test & Build`, both E2E, and **`rc-smoke/github`** green on the RC PR head.
2. Apply label **`pass QA ready for deploy`**.
3. Merge the PR manually to `master` after the promote bot strips `-rcN`.