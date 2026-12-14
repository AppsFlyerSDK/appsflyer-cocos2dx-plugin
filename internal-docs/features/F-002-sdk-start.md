---
id: F-002
name: SDK Start
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-001, F-003, F-004]
---

## Business Purpose
Starts the SDK session that sends the install / launch request and triggers conversion data and deferred deep links. `awaitResponse = true` makes the task complete only after the server responds.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
After `init` succeeds. The sample calls it from the session-ready callback (`onSessionReadyStart` in `Classes/AfQa/AfQaAutoRun.cpp`) with `start(true)`; `docs/snippets/ios-minimal-init.cpp` uses `start(false)`.

---

## Call Chain
```
AppsFlyerX::start(bool awaitResponse, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::start(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("start", {awaitResponse})
       iOS: executeRpc("start", {awaitResponse})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

Android: `isBlockingRpc("start", params)` is true only when `awaitResponse` is true; then it must not run on the main looper.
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
| **Input** | `start`: `bool awaitResponse, AppsFlyerCompletion onComplete` |
| **Output** | `start`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_start_await_response_wires_param` in `tests/af-task/AppsFlyerTaskTests.cpp`; `startRespectsAwaitResponse` in `proj.android-studio/app/src/test/kotlin/com/appsflyer/cocos2dx/rpc/BlockingRpcClassificationTest.kt`. E2E: E2E-001 `sdk_started`, SMOKE-001 `sdk_started`.

---

## Known Limitations
- An awaited `start` holds the single C++ worker (and the single Kotlin executor) until the response or the 30 s bridge timeout; every later call waits behind it.
- There is no automatic start on either platform in 7.x; the app must call `start`.

---

## Dependencies
```mermaid
flowchart LR
    F002["F-002 · SDK Start"]:::sdkCore
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F002 -->|"needs initialized SDK"| F001
    F002 -->|"async RPC transport"| F003
    F002 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
```
