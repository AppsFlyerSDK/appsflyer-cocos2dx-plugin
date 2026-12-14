---
id: F-036
name: Push Notification Measurement
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Attributes app opens from push notifications (re-engagement) and tells the SDK where the deep link sits in the payload.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When a notification is opened; `addPushNotificationDeepLinkPath` before `start`.

---

## Call Chain
```
AppsFlyerX::handlePushNotification(const cocos2d::ValueMap& pushPayload, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::handlePushNotification(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("handlePushNotification", {pushPayload})

AppsFlyerX::sendPushNotificationData(const SendPushNotificationDataParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::sendPushNotificationData(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("sendPushNotificationData", {additionalParameters, campaign, isRetargeting, pid})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::addPushNotificationDeepLinkPath(const std::vector<std::string>& deepLinkPath, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::addPushNotificationDeepLinkPath(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("addPushNotificationDeepLinkPath", {deepLinkPath})
       iOS: executeRpc("addPushNotificationDeepLinkPath", {deepLinkPath})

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
| **Input** | `handlePushNotification`: `const cocos2d::ValueMap& pushPayload, AppsFlyerCompletion onComplete`<br>`sendPushNotificationData`: `const SendPushNotificationDataParams& params, AppsFlyerCompletion onComplete`<br>`addPushNotificationDeepLinkPath`: `const std::vector<std::string>& deepLinkPath, AppsFlyerCompletion onComplete` |
| **Output** | `handlePushNotification`: `AppsFlyerTask`; `dataJson` = null<br>`sendPushNotificationData`: `AppsFlyerTask`; `dataJson` = null<br>`addPushNotificationDeepLinkPath`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- `handlePushNotification` is iOS-only and `sendPushNotificationData` Android-only; there is no single cross-platform call.

---

## Dependencies
```mermaid
flowchart LR
    F036["F-036 · Push Notification Measurement"]:::measurement
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F036 -->|"async RPC transport"| F003
    F036 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
