---
id: F-037
name: Cross-Promotion
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Measures cross-promotion impressions and clicks to another app of the same advertiser.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When a cross-promo creative is shown / clicked.

---

## Call Chain
```
AppsFlyerX::logCrossPromoteImpression(const LogCrossPromoteImpressionParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logCrossPromoteImpression(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logCrossPromoteImpression", {appId, campaign, userParams})
       iOS: executeRpc("logCrossPromoteImpression", {appId, campaign, userParams})

AppsFlyerX::logAndOpenStore(const LogAndOpenStoreParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logAndOpenStore(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logAndOpenStore", {campaign, promotedAppId, userParams})
       iOS: executeRpc("logAndOpenStore", {campaign, promotedAppId, userParams})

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
| **Input** | `logCrossPromoteImpression`: `const LogCrossPromoteImpressionParams& params, AppsFlyerCompletion onComplete`<br>`logAndOpenStore`: `const LogAndOpenStoreParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `logCrossPromoteImpression`: `AppsFlyerTask`; `dataJson` = null<br>`logAndOpenStore`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- `logAndOpenStore` opens the store from native code.

---

## Dependencies
```mermaid
flowchart LR
    F037["F-037 · Cross-Promotion"]:::measurement
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F037 -->|"async RPC transport"| F003
    F037 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
