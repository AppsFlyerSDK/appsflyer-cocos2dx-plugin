---
id: F-015
name: Android Session Lifecycle (onPause, logSession)
type: sdkCore
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-001, F-003, F-004]
---

## Business Purpose
Tells the Android SDK when the app goes to the background, and lets the app log a session manually.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
`onPause` from `AppDelegate::applicationDidEnterBackground` (sample, Android only). `logSession` when the app manages sessions itself.

---

## Call Chain
```
AppsFlyerX::onPause(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::onPause(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("onPause", {—})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

AppsFlyerX::logSession(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logSession(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logSession", {—})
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
| `Classes/AppDelegate.cpp` | Sample `AppsFlyerX::onPause()` in `applicationDidEnterBackground` |

---

## Input / Output
| | |
|--|--|
| **Input** | `onPause`: `AppsFlyerCompletion onComplete`<br>`logSession`: `AppsFlyerCompletion onComplete` |
| **Output** | `onPause`: `AppsFlyerTask`; `dataJson` = null<br>`logSession`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- `onPause` is marked `cocos2dx: public` in the schema only for this plugin (`plugins.default: none`).
- Both return 501 on iOS.

---

## Dependencies
```mermaid
flowchart LR
    F015["F-015 · Android Session Lifecycle (onPause, logSession)"]:::sdkCore
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F015 -->|"needs initialized SDK"| F001
    F015 -->|"async RPC transport"| F003
    F015 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
```
