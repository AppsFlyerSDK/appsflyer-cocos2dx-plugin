---
id: F-026
name: Apple Ads and SKAdNetwork Opt-Out
type: privacyAndIdentity
platform: ios
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Turns off Apple Search Ads / Apple Ads attribution collection and SKAdNetwork conversion-value handling.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setDisableCollectASA(bool disable, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setDisableCollectASA(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setDisableCollectASA", {disable})

AppsFlyerX::setDisableAppleAdsAttribution(bool disable, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setDisableAppleAdsAttribution(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setDisableAppleAdsAttribution", {disable})

AppsFlyerX::setDisableSKAdNetwork(bool disable, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setDisableSKAdNetwork(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setDisableSKAdNetwork", {disable})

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
| **Input** | `setDisableCollectASA`: `bool disable, AppsFlyerCompletion onComplete`<br>`setDisableAppleAdsAttribution`: `bool disable, AppsFlyerCompletion onComplete`<br>`setDisableSKAdNetwork`: `bool disable, AppsFlyerCompletion onComplete` |
| **Output** | `setDisableCollectASA`: `AppsFlyerTask`; `dataJson` = null<br>`setDisableAppleAdsAttribution`: `AppsFlyerTask`; `dataJson` = null<br>`setDisableSKAdNetwork`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- Two overlapping Apple Ads switches exist (`setDisableCollectASA`, `setDisableAppleAdsAttribution`); the schema keeps both.
- All return 501 on Android.

---

## Dependencies
```mermaid
flowchart LR
    F026["F-026 · Apple Ads and SKAdNetwork Opt-Out"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F026 -->|"async RPC transport"| F003
    F026 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
