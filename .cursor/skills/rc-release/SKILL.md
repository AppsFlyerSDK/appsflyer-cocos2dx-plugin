---
name: rc-release
description: Maps the Cocos2d-x six-stage RC pipeline to workflow files. Use when editing or debugging rc-release, rc-smoke, promote-release, or production-release.
globs: .github/workflows/rc-release.yml,.github/workflows/rc-smoke.yml,.github/workflows/promote-release.yml,.github/workflows/production-release.yml,.af-e2e/**,.af-smoke/rc-test-plan.json,scripts/af-scenario-runner.sh
---

# RC release — AppsFlyer Cocos2d-x

Publish path: **GitHub prerelease + source tag** (no npm). Smoke check-run: **`rc-smoke/github`**.

## Sources of truth

- [`../../../appsflyer-mobile-plugin-tooling/contracts/rc-release-contract.md`](../../../appsflyer-mobile-plugin-tooling/contracts/rc-release-contract.md)
- Operator manual: [`../../doc/RELEASE_USER_MANUAL.md`](../../doc/RELEASE_USER_MANUAL.md)
- Version surfaces + stage map: [`.af-release/rc-plan.json`](../../.af-release/rc-plan.json); bump script [`scripts/update-plugin-versions.sh`](../../scripts/update-plugin-versions.sh) (optional `android_rpc_version` → BOM POM resolve)

## Stage → workflow

| Stage | File | Trigger |
| --- | --- | --- |
| RC-PREP | `.github/workflows/rc-release.yml` | `prepare-branch` |
| RC-E2E | `android-e2e.yml`, `ios-e2e.yml` | `workflow_call` |
| RC-PUBLISH | `rc-release.yml` | `publish-rc` (`dry_run` honoured) |
| RC-SMOKE | `rc-smoke.yml` | `workflow_run` after RC Release |
| RC-PROMOTE | `promote-release.yml` | label `pass QA ready for deploy` |
| RC-SMOKE gate PR | `rc-smoke-gate.yml` | waits for `rc-smoke/github` on release PRs |
| RC-RELEASE | `production-release.yml` | merged PR from `releases/**` |

Expected PR checks before promote: `Lint, Test & Build`, both E2E, **`rc-smoke/github`** (and optional **`Verify rc-smoke/github`** waiter job).

## Secrets

- `ENV_FILE` for E2E/smoke only — bundled as `Resources/af-qa.env` via `cocos-prepare-qa-env.sh` ([`../../docs/QA-E2E.md`](../../docs/QA-E2E.md)).
- No `CI_DEV_GITHUB_TOKEN` / `AR_TOKEN` — see [`../../docs/ci-authentication.md`](../../docs/ci-authentication.md).