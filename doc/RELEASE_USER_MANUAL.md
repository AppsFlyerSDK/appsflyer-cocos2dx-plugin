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

- `base_branch` — default `master`
- `plugin_version` — e.g. `7.0.0-rc1`
- `ios_rpc_version`, `ios_framework_version`, `android_sdk_bom_version`
- `android_rpc_version` — optional strict bridge pin; when empty, RC-PREP resolves `af-android-plugin-bridge` from the BOM POM (`scripts/resolve-android-rpc-from-bom.sh` → `https://art.af-sdk.io/android/maven/`)

Rehearsal: `dry_run=true`, `skip_e2e=false` or `skip_e2e=true` only with `dry_run=true`.

### Version surfaces (RC-PREP + promote)

Maintained by `scripts/update-plugin-versions.sh` and verified by `scripts/verify-version-consistency.sh` (also in **Lint, Test & Build**):

| Surface | Purpose |
| --- | --- |
| `version/plugin-version.json` | Canonical semver + native + `rpcSchemaVersion` |
| `version/ios-spm-versions.json` | SwiftPM pins for `setup-ios-spm.sh` |
| `version/android-sdk-versions.json` | BOM, bridge, minimum API |
| `schema/rpc-schema.version` | Maven/schema pin (not bumped by RC; copied from `plugin-version.json`) |
| `proj.android-studio/app/build.gradle` | `af-android-sdk-bom` + `af-android-plugin-bridge` |
| `Classes/AppsFlyer/generated/AppsFlyerPluginMetadata.generated.h` | `kAppsFlyerPluginVersion` |
| `README.md` | “This plugin is built for” SDK lines (auto-sed on RC-PREP) |
| `docs/Android-README.md` | Gradle example BOM + bridge versions (auto-sed on RC-PREP) |
| `CHANGELOG.md` | GA notes live under `## X.Y.Z`; RC prep inserts `## X.Y.Z-rcN` under `## Unreleased`; promote renames RC heading → `## X.Y.Z` |

**Not auto-updated on RC dispatch** (edit manually when behavior or pins change): `docs/iOS-README.md`, `docs/API.md`, `docs/Migration-Guide.md`, `schema/README.md`, `doc/RELEASE_USER_MANUAL.md` — they point at `version/*.json` or stable flows instead of hard-coded SDK literals where possible.

RPC schema JSON/codegen are **not** part of RC dispatch — refresh locally when the contract changes (`schema/README.md`).

### GitHub release notes

`scripts/render-github-release-notes.sh` builds the body for RC prereleases and production releases:

- If `CHANGELOG.md` has a non-empty `## <version>` section, that text is used.
- Otherwise: generic bullets — Android SDK → `androidSdkBomVersion`, iOS SDK → `iosFrameworkVersion` (and AppsFlyerRPC if it differs), from `version/plugin-version.json`.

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