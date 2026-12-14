---
id: F-035
name: Uninstall Measurement
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Sends the push token so AppsFlyer can measure uninstalls via silent pushes; iOS can target the APNs sandbox.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When the push token is received (FCM `onNewToken` / `didRegisterForRemoteNotificationsWithDeviceToken`).

---

## Call Chain
```
AppsFlyerX::updateServerUninstallToken(const std::string& token, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::updateServerUninstallToken(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("updateServerUninstallToken", {token})
       iOS: executeRpc("registerUninstall", {deviceToken})

AppsFlyerX::setUseUninstallSandbox(bool sandbox, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUseUninstallSandbox(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setUseUninstallSandbox", {sandbox})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

iOS sends wire `registerUninstall` with `{"deviceToken": <hex string>}` (the schema requires an even-length hex string).
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h` | Public `AppsFlyerX` facade (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.h` | Parameter structs and enums (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp` | Wire encoders per platform (generated) |
| `schema/appsflyer-plugins-rpc-schema.json` | RPC contract for these methods |
| `proj.ios_mac/ios/AppController.mm` | Sample `didRegisterForRemoteNotificationsWithDeviceToken` ignores the token |

---

## Input / Output
| | |
|--|--|
| **Input** | `updateServerUninstallToken`: `const std::string& token, AppsFlyerCompletion onComplete`<br>`setUseUninstallSandbox`: `bool sandbox, AppsFlyerCompletion onComplete` |
| **Output** | `updateServerUninstallToken`: `AppsFlyerTask`; `dataJson` = null<br>`setUseUninstallSandbox`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- The integrator must hex-encode the APNs token on iOS.
- `setUseUninstallSandbox` is iOS-only.
- Like F-022, the generated function does not compile on non-mobile platforms.

---

## Dependencies
```mermaid
flowchart LR
    F035["F-035 · Uninstall Measurement"]:::measurement
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F035 -->|"async RPC transport"| F003
    F035 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
