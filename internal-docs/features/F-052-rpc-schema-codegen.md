---
id: F-052
name: RPC Schema and C++ Codegen
type: buildAndPackaging
platform: both
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Keeps the C++ API in lock-step with the shared AppsFlyer plugin RPC contract, so every plugin exposes the same methods with the same wire format.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When the schema pin changes or the generator changes; CI checks parity on every PR.

---

## Call Chain
```
schema/appsflyer-plugins-rpc-schema.json (Maven com.appsflyer.plugins:appsflyer-plugins-rpc-schema, pin schema/rpc-schema.version)
  ← scripts/download_rpc_schema_from_gar.sh (maintainer-local, GAR credentials)
scripts/codegen/run.sh → builds tools/af-schema-compiler (main.cpp, generator.cpp, schema_model.cpp)
  → writes Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.{h,cpp}, AppsFlyerXSchemaMethods.generated.h,
     AppsFlyerPluginMetadata.generated.h (from version/plugin-version.json)
scripts/verify-schema-codegen.sh → regenerates and diffs against the committed files (CI job "schema-codegen-parity")
```

---

## Files
| File | Role |
|------|------|
| `schema/appsflyer-plugins-rpc-schema.json` | RPC contract (86 methods; 81 public for Cocos) |
| `schema/README.md` | Refresh and codegen procedure |
| `tools/af-schema-compiler/src/generator.cpp` | C++ emitter (`wireJsonKeyForPlatform`, structs, transforms) |
| `scripts/codegen/run.sh` | Codegen entry |
| `scripts/verify-schema-codegen.sh` | Parity check |
| `Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h` | Generated facade |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp` | Generated encoders |

---

## Input / Output
| | |
|--|--|
| **Input** | Schema JSON + `version/plugin-version.json`. |
| **Output** | Committed generated C++. |

---

## Tests
CI: `schema-codegen-parity` job in `.github/workflows/lint-test-build.yml`.

---

## Known Limitations
- The generator ignores mapping `path` for non-purchase methods (see F-050).
- Platform-split encoders have no fallback branch, so generated code does not compile for desktop targets (see F-022, F-035, F-001).
- `schema/README.md` says 79 public methods; the generated facade has 81.

---

## Dependencies
```mermaid
flowchart LR
    F052["F-052 · RPC Schema and C++ Codegen"]:::buildAndPackaging
    classDef buildAndPackaging fill:#7048E8,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
