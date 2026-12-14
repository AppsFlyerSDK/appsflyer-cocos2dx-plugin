---
id: F-030
name: In-App Events
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-002, F-003, F-004, F-040]
---

## Business Purpose
Logs in-app events with values (revenue, content, custom keys). This is the core measurement API.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Any time after `start`. `awaitResponse = true` completes the task after the server responds.

---

## Call Chain
```
AppsFlyerX::logEvent(const LogEventParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logEvent(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logEvent", {awaitResponse, eventName, eventValues})
       iOS: executeRpc("logEvent", {awaitResponse, eventName, eventValues})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

Android: `isBlockingRpc("logEvent", …)` is false, so fire-and-forget events may be sent from the main looper.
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
| **Input** | `logEvent`: `const LogEventParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `logEvent`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
`logEventFireAndForgetIsFastLane` in `proj.android-studio/app/src/test/kotlin/com/appsflyer/cocos2dx/rpc/BlockingRpcClassificationTest.kt`. E2E: E2E-001 (`event_*`), E2E-004 (custom event with revenue, currency and nested metadata).

---

## Known Limitations
- Nested `ValueMap` values are sent as nested JSON; how the native SDK flattens them is native behaviour.

---

## Dependencies
```mermaid
flowchart LR
    F030["F-030 · In-App Events"]:::measurement
    F002["F-002 · SDK Start"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F040["F-040 · In-App Event Name Constants"]:::measurement
    F030 -->|"events need a started session"| F002
    F030 -->|"async RPC transport"| F003
    F030 -->|"AppsFlyerTask completion"| F004
    F030 -->|"standard event names"| F040
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef measurement fill:#E8590C,color:#fff
```
