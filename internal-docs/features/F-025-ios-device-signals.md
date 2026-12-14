---
id: F-025
name: iOS Device Signals (IDFV, device name, language)
type: privacyAndIdentity
platform: ios
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Controls IDFV and device-name collection and lets the app report its UI language on iOS.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setDisableIDFVCollection(bool disable, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setDisableIDFVCollection(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setDisableIDFVCollection", {disable})

AppsFlyerX::setShouldCollectDeviceName(bool collect, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setShouldCollectDeviceName(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setShouldCollectDeviceName", {collect})

AppsFlyerX::setCurrentDeviceLanguage(const std::string& language, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setCurrentDeviceLanguage(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setCurrentDeviceLanguage", {language})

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
| **Input** | `setDisableIDFVCollection`: `bool disable, AppsFlyerCompletion onComplete`<br>`setShouldCollectDeviceName`: `bool collect, AppsFlyerCompletion onComplete`<br>`setCurrentDeviceLanguage`: `const std::string& language, AppsFlyerCompletion onComplete` |
| **Output** | `setDisableIDFVCollection`: `AppsFlyerTask`; `dataJson` = null<br>`setShouldCollectDeviceName`: `AppsFlyerTask`; `dataJson` = null<br>`setCurrentDeviceLanguage`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list). (`setCurrentDeviceLanguage`)

---

## Known Limitations
- All return 501 on Android.

---

## Dependencies
```mermaid
flowchart LR
    F025["F-025 · iOS Device Signals (IDFV, device name, language)"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F025 -->|"async RPC transport"| F003
    F025 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
