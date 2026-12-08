# CI authentication (public repo)

This plugin’s GitHub Actions workflows use the **built-in `GITHUB_TOKEN`** only. There is **no** `CI_DEV_GITHUB_TOKEN`, **`AR_TOKEN`**, or other private registry secret in CI.

## What runs in CI

| Capability | Token | Notes |
| --- | --- | --- |
| Push release branch (RC-PREP) | `GITHUB_TOKEN` | `permissions: contents: write` on `rc-release.yml` |
| Create prerelease / production release | `GITHUB_TOKEN` | `contents: write` |
| Open/update RC PR | `GITHUB_TOKEN` | `pull-requests: write` |
| Promote strip commit on release branch | `GITHUB_TOKEN` | `promote-release.yml` job permissions |
| Read RC workflow inputs / releases (smoke) | `GITHUB_TOKEN` | `actions: read` + `contents: read` on `rc-smoke.yml` |
| Post `rc-smoke/github` check-run | `GITHUB_TOKEN` | `checks: write` |
| Resolve Android RPC bridge from BOM (RC-PREP) | *(none)* | Public Maven `https://art.af-sdk.io/android/maven/` via [`scripts/resolve-android-rpc-from-bom.sh`](../scripts/resolve-android-rpc-from-bom.sh) |

Repository settings must allow this:

**Settings → Actions → General → Workflow permissions** → **Read and write permissions** (not “Read repository contents only”).

If branch protection blocks the default `GITHUB_ACTIONS` actor from pushing to `releases/**`, either:

- add a ruleset exception for `github-actions[bot]` on those branches, or  
- run **RC-PREP locally** (bump + push release branch) and use RC workflows only for CI/E2E/publish on the existing branch.

## Schema / codegen (manual only)

CI **never** calls Google Artifact Registry. The job **Schema codegen parity (committed)** runs [`scripts/verify-schema-codegen.sh`](../scripts/verify-schema-codegen.sh) against the **committed** `schema/appsflyer-plugins-rpc-schema.json` and `Classes/AppsFlyer/generated/*`.

Maintainers refresh schema **on their machine**:

1. Authenticate locally (`gcloud auth login` or `AR_TOKEN` in **gitignored** `schema/gar.local.env` — never in GitHub).
2. `./scripts/download_rpc_schema_from_gar.sh`
3. `./scripts/codegen/run.sh`
4. Commit schema JSON, `schema/rpc-schema.version`, and generated C++.

See [`schema/README.md`](../schema/README.md).

## Secrets still required for QA

| Secret | Purpose |
| --- | --- |
| `ENV_FILE` | QA `DEV_KEY` / `APP_ID` for E2E and smoke → `af-qa.env` ([`github-actions-ENV_FILE.md`](github-actions-ENV_FILE.md), [`QA-E2E.md`](QA-E2E.md)) |

Optional: `CI_SLACK_WEBHOOK_URL`, `CI_JIRA_*` for notifications.