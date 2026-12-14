---
id: F-011
name: Debug Logging and Log Level
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Turns on native SDK debug logs for integration work, and on Android picks the log level.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `init` (the sample calls `enableDebug(true)` first in the init chain).

---

## Call Chain
```
AppsFlyerX::enableDebug(bool enabled, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::enableDebug(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("isDebug", {isDebug})
       iOS: executeRpc("isDebug", {isDebug})

AppsFlyerX::setLogLevel(LogLevel logLevel, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setLogLevel(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setLogLevel", {logLevel})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

`enableDebug` sends wire method `isDebug` with `{"isDebug": …}`. `setLogLevel` maps `LogLevel` through `schemaKey_LogLevel` → `resolveTransform_androidLogLevel` ("debug" → "DEBUG").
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
| **Input** | `enableDebug`: `bool enabled, AppsFlyerCompletion onComplete`<br>`setLogLevel`: `LogLevel logLevel, AppsFlyerCompletion onComplete` |
| **Output** | `enableDebug`: `AppsFlyerTask`; `dataJson` = null<br>`setLogLevel`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_set_log_level_android_wire_transform` in `tests/af-task/AppsFlyerTaskTests.cpp`.

---

## Known Limitations
- `setLogLevel` is Android-only (501 on iOS).
- CHANGELOG 7.1.0 mentions an `androidLogLevel` field that does not exist on the C++ API; the parameter is `LogLevel`.

---

## Dependencies
```mermaid
flowchart LR
    F011["F-011 · Debug Logging and Log Level"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F011 -->|"async RPC transport"| F003
    F011 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
```
