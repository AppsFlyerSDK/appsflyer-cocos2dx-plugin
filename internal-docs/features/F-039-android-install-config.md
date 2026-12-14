---
id: F-039
name: Android Install Configuration
type: measurement
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Android-only install settings: override the app ID, mark the install as an update, and collect data from the launcher Activity.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setAppId(const std::string& appId, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setAppId(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setAppId", {appId})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::setIsUpdate(bool isUpdate, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setIsUpdate(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setIsUpdate", {isUpdate})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::collectDataFromLauncherActivity(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::collectDataFromLauncherActivity(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("collectDataFromLauncherActivity", {—})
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
| **Input** | `setAppId`: `const std::string& appId, AppsFlyerCompletion onComplete`<br>`setIsUpdate`: `bool isUpdate, AppsFlyerCompletion onComplete`<br>`collectDataFromLauncherActivity`: `AppsFlyerCompletion onComplete` |
| **Output** | `setAppId`: `AppsFlyerTask`; `dataJson` = null<br>`setIsUpdate`: `AppsFlyerTask`; `dataJson` = null<br>`collectDataFromLauncherActivity`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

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
    F039["F-039 · Android Install Configuration"]:::measurement
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F039 -->|"async RPC transport"| F003
    F039 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
