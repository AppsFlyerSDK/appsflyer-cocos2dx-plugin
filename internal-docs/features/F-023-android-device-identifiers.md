---
id: F-023
name: Android Device Identifiers
type: privacyAndIdentity
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Controls which Android device identifiers are collected, and lets the app supply IMEI / OAID / Android ID itself (for example on devices without Google Play services).

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setCollectAndroidID(bool isCollect, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setCollectAndroidID(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setCollectAndroidID", {isCollect})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::setImeiData(const std::string& imei, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setImeiData(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setImeiData", {imei})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::setOaidData(const std::string& oaid, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setOaidData(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setOaidData", {oaid})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::setAndroidIdData(const std::string& androidId, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setAndroidIdData(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setAndroidIdData", {androidId})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::disableAppSetId(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::disableAppSetId(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("disableAppSetId", {—})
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
| **Input** | `setCollectAndroidID`: `bool isCollect, AppsFlyerCompletion onComplete`<br>`setImeiData`: `const std::string& imei, AppsFlyerCompletion onComplete`<br>`setOaidData`: `const std::string& oaid, AppsFlyerCompletion onComplete`<br>`setAndroidIdData`: `const std::string& androidId, AppsFlyerCompletion onComplete`<br>`disableAppSetId`: `AppsFlyerCompletion onComplete` |
| **Output** | `setCollectAndroidID`: `AppsFlyerTask`; `dataJson` = null<br>`setImeiData`: `AppsFlyerTask`; `dataJson` = null<br>`setOaidData`: `AppsFlyerTask`; `dataJson` = null<br>`setAndroidIdData`: `AppsFlyerTask`; `dataJson` = null<br>`disableAppSetId`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list). (`setCollectAndroidID`)

---

## Known Limitations
- All return 501 on iOS.

---

## Dependencies
```mermaid
flowchart LR
    F023["F-023 · Android Device Identifiers"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F023 -->|"async RPC transport"| F003
    F023 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
