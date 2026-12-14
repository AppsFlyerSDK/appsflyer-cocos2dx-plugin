---
id: F-055
name: Version Pins and Consistency Check
type: buildAndPackaging
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-009]
---

## Business Purpose
Keeps the plugin version and every native pin consistent across build files, docs and generated code.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
At RC-PREP and in CI on every PR.

---

## Call Chain
```
version/plugin-version.json (canonical) ← scripts/update-plugin-versions.sh (RC-PREP)
  → version/ios-spm-versions.json, version/android-sdk-versions.json, schema/rpc-schema.version, build.gradle,
     README "built for", docs/Android-README.md, CHANGELOG.md
scripts/verify-version-consistency.sh checks every pin + generated kAppsFlyerPluginVersion (CI job verify-version-consistency)
```

---

## Files
| File | Role |
|------|------|
| `version/plugin-version.json` | Canonical pins |
| `scripts/update-plugin-versions.sh` | Bump script |
| `scripts/verify-version-consistency.sh` | Consistency check |
| `scripts/resolve-android-rpc-from-bom.sh` | Bridge version from BOM POM |

---

## Input / Output
| | |
|--|--|
| **Input** | Target versions. |
| **Output** | Consistent pins across the repo. |

---

## Tests
CI: `verify-version-consistency` job.

---

## Known Limitations
- CHANGELOG heading check is a warning, not a failure.

---

## Dependencies
```mermaid
flowchart LR
    F055["F-055 · Version Pins and Consistency Check"]:::buildAndPackaging
    F009["F-009 · Plugin Metadata Reporting (setPluginInfo)"]:::sdkCore
    F055 -->|"plugin version reported to native"| F009
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
