---
id: F-028
name: Partner Data
type: privacyAndIdentity
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Sends extra key-value data to a specific partner integration.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setPartnerData(const SetPartnerDataParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setPartnerData(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setPartnerData", {data, partnerId})
       iOS: executeRpc("setPartnerData", {data, partnerId})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h` | Public `AppsFlyerX` facade (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.h` | Parameter structs and enums (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp` | Wire encoders per platform (generated) |
| `schema/appsflyer-plugins-rpc-schema.json` | RPC contract for these methods |

---

## Input / Output
| | |
|--|--|
| **Input** | `setPartnerData`: `const SetPartnerDataParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `setPartnerData`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- None known beyond the shared transport limits in F-003.

---

## Dependencies
```mermaid
flowchart LR
    F028["F-028 · Partner Data"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F028 -->|"async RPC transport"| F003
    F028 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
