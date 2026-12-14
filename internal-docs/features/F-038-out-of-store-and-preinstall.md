---
id: F-038
name: Out-of-Store and Preinstall Attribution
type: measurement
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Supports Android apps distributed outside Google Play and preinstalled by OEMs / carriers.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setOutOfStore(const std::string& sourceName, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setOutOfStore(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setOutOfStore", {sourceName})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::getOutOfStore(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::getOutOfStore(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("getOutOfStore", {—})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::setPreinstallAttribution(const SetPreinstallAttributionParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setPreinstallAttribution(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setPreinstallAttribution", {campaign, mediaSource, siteId})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::isPreInstalledApp(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::isPreInstalledApp(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("isPreInstalledApp", {—})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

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
| **Input** | `setOutOfStore`: `const std::string& sourceName, AppsFlyerCompletion onComplete`<br>`getOutOfStore`: `AppsFlyerCompletion onComplete`<br>`setPreinstallAttribution`: `const SetPreinstallAttributionParams& params, AppsFlyerCompletion onComplete`<br>`isPreInstalledApp`: `AppsFlyerCompletion onComplete` |
| **Output** | `setOutOfStore`: `AppsFlyerTask`; `dataJson` = null<br>`getOutOfStore`: `AppsFlyerTask`; `dataJson` = string or null<br>`setPreinstallAttribution`: `AppsFlyerTask`; `dataJson` = null<br>`isPreInstalledApp`: `AppsFlyerTask`; `dataJson` = boolean<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- All return 501 on iOS.

---

## Dependencies
```mermaid
flowchart LR
    F038["F-038 · Out-of-Store and Preinstall Attribution"]:::measurement
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F038 -->|"async RPC transport"| F003
    F038 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
