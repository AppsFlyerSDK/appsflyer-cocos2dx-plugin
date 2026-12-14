---
id: F-045
name: Session Ready Listener
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-008]
---

## Business Purpose
Tells the game when the native SDK session is ready, so it can call `start` / log events at the right time.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
After `init`; the sample starts the SDK inside the callback.

---

## Call Chain
```
Hand-written: appsflyer::registerSessionReadyListener(void(*)()) → registerListenerRpc("registerSessionReadyListener")
event "onSessionReady" → gListeners.onSessionReady(); unregister → executeRpc("unregisterSessionReadyListener") on both platforms

AppsFlyerX::isSessionReady(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::isSessionReady(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("isSessionReady", {—})
       iOS: executeRpc("isSessionReady", {—})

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
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | Hand-written listener registration and event demux |

---

## Input / Output
| | |
|--|--|
| **Input** | `registerSessionReadyListener`: `void (*onSessionReady)(), AppsFlyerCompletion onComplete`<br>`unregisterSessionReadyListener`: `AppsFlyerCompletion onComplete`<br>`isSessionReady`: `AppsFlyerCompletion onComplete` |
| **Output** | `registerSessionReadyListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>`unregisterSessionReadyListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>`isSessionReady`: `AppsFlyerTask`; `dataJson` = boolean<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_task_completes_on_game_thread` (uses `isSessionReady`) in `tests/af-task/AppsFlyerTaskTests.cpp`. Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list).

---

## Known Limitations
- Plain function pointer callback (no captures).

---

## Dependencies
```mermaid
flowchart LR
    F045["F-045 · Session Ready Listener"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F008["F-008 · RPC Event Demux and Listener Registry"]:::sdkCore
    F045 -->|"async RPC transport"| F003
    F045 -->|"AppsFlyerTask completion"| F004
    F045 -->|"events demuxed here"| F008
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
