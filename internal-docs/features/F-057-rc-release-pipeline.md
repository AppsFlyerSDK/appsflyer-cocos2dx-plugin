---
id: F-057
name: RC and Production Release Pipeline
type: buildAndPackaging
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-055, F-056, F-058]
---

## Business Purpose
Takes a version from release candidate to a published GitHub release with E2E and smoke gates.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Manually dispatched by the release owner; production release on merge to `master`.

---

## Call Chain
```
rc-release.yml (dispatch) → validate → prepare-branch (update-plugin-versions.sh, CHANGELOG, release branch + PR)
  → run-ci (lint-test-build.yml) → android-e2e.yml / ios-e2e.yml (.af-e2e/test-plan.json) → publish-rc (GitHub prerelease)
rc-smoke.yml → check-run rc-smoke/github (.af-smoke/rc-test-plan.json); rc-smoke-gate.yml on PRs to master
promote-release.yml (label "pass QA ready for deploy") → rc-promote-strip-rc.sh
production-release.yml (merge to master) → GitHub release vX.Y.Z (render-github-release-notes.sh)
```

---

## Files
| File | Role |
|------|------|
| `.github/workflows/rc-release.yml` | RC-PREP / RC-PUBLISH |
| `.github/workflows/promote-release.yml` | RC-PROMOTE |
| `.github/workflows/production-release.yml` | RC-RELEASE |
| `.github/workflows/rc-smoke.yml` | RC-SMOKE |
| `doc/RELEASE_USER_MANUAL.md` | Operator manual |
| `.cursor/rules/rc-release-pipeline.mdc` | Existing Cursor rule |
| `.cursor/skills/rc-release/SKILL.md` | Existing Cursor skill |

---

## Input / Output
| | |
|--|--|
| **Input** | Versions + dispatch inputs. |
| **Output** | GitHub prerelease / release tags. |

---

## Tests
Self-testing via `dry_run=true` rehearsals.

---

## Known Limitations
- Schema refresh is not part of the pipeline (maintainer-local).
- E2E / smoke need the `ENV_FILE` secret and self-hosted or macOS runners.

---

## Dependencies
```mermaid
flowchart LR
    F057["F-057 · RC and Production Release Pipeline"]:::buildAndPackaging
    F055["F-055 · Version Pins and Consistency Check"]:::buildAndPackaging
    F056["F-056 · CI: Lint, Test & Build"]:::buildAndPackaging
    F058["F-058 · QA Sample App and E2E Plans"]:::buildAndPackaging
    F057 -->|"bumps pins"| F055
    F057 -->|"RC-CI"| F056
    F057 -->|"RC-E2E / smoke on the sample"| F058
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
