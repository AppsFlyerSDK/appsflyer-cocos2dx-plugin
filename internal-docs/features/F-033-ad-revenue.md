---
id: F-033
name: Ad Revenue
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-002, F-003, F-004]
---

## Business Purpose
Logs impression-level ad revenue from mediation networks.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On each ad impression revenue callback from the mediation SDK.

---

## Call Chain
```
AppsFlyerX::logAdRevenue(const LogAdRevenueParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logAdRevenue(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logAdRevenue", {additionalParameters, currencyIso4217Code, mediationNetwork, monetizationNetwork, revenue})
       iOS: executeRpc("logAdRevenue", {additionalParameters, currencyIso4217Code, mediationNetwork, monetizationNetwork, revenue})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

`mediationNetwork` goes through `detail::schemaKey_MediationNetwork` → `resolveValueMap_logAdRevenue_mediationNetwork` (platform value maps: e.g. `customMediation` → `custom_mediation` on Android, `custom` on iOS).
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
| **Input** | `logAdRevenue`: `const LogAdRevenueParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `logAdRevenue`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_log_ad_revenue_mediation_network_schema_value_map` in `tests/af-task/AppsFlyerTaskTests.cpp`. Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list).

---

## Known Limitations
- `revenue` and `mediationNetwork` have no defaults in `LogAdRevenueParams`; uninitialised fields send garbage values.

---

## Dependencies
```mermaid
flowchart LR
    F033["F-033 · Ad Revenue"]:::measurement
    F002["F-002 · SDK Start"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F033 -->|"needs a started session"| F002
    F033 -->|"async RPC transport"| F003
    F033 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
