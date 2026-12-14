---
id: F-006
name: Android Kotlin RPC Bridge
type: sdkCore
platform: android
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Connects the C++ transport to the AppsFlyer Android plugin bridge (`AppsFlyerRpcHandler`) and delivers native events back to C++. Without it no Android call reaches the SDK.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On every Android RPC; context set up in `AppActivity.onCreate`.

---

## Call Chain
```
C++ JNI → AppsFlyerCocosRpcBridge.executeRpcBlocking(requestJson)     [proj.android-studio/…/AppsFlyerCocosRpcBridge.kt]
  → executeRpcBlockingUnsafe: parse {method, params}
       main looper && isBlockingRpc(method, params) → error 503 "Blocking RPC not allowed on main thread"
       rpcExecutor (Executors.newSingleThreadExecutor) → dispatchRequest → executeRpcSync
            no context → 503 "AppsFlyer RPC context not ready"
            handler().execute(buildRpcRequest(method, params))   (AppsFlyerRpcHandler, af-android-plugin-bridge)
            → normalizeRpcResponse: Success → {"success":true,"data":…}; VoidSuccess → data null; Error → normalizeRpcError
       latch.await(30 s) → 504 on timeout
Context: AppActivity.onCreate → AppsFlyerCocosRpcBridge.onActivityCreated(this) BEFORE super.onCreate
         → AppsFlyerCocosContextHolder.setAppContext / attachActivity; onDestroy → detachActivity
Events: AppsFlyerRpcHandler pluginNotifier → AppsFlyerCocosEventBus.publish (main looper, 64-event buffer)
         → nativeDeliverRpcEvent (JNI) → Java_com_appsflyer_cocos2dx_rpc_AppsFlyerCocosRpcBridge_nativeDeliverRpcEvent
         → appsflyer::rpc::onNativeRpcEventFromBridge   [Classes/AppsFlyer/AppsFlyerRpc.cpp]  (F-008)
```

---

## Files
| File | Role |
|------|------|
| `proj.android-studio/app/src/main/kotlin/com/appsflyer/cocos2dx/rpc/AppsFlyerCocosRpcBridge.kt` | `AppsFlyerCocosRpcBridge`, `AppsFlyerCocosContextHolder`, `AppsFlyerCocosEventBus`, `isBlockingRpc`, envelope normalisers |
| `proj.android-studio/app/src/org/cocos2dx/cpp/AppActivity.java` | Sample Activity hooks (`onActivityCreated`, `onNewIntent`, `onActivityDestroyed`) |
| `proj.android-studio/app/build.gradle` | `af-android-plugin-bridge` + BOM dependencies, Kotlin source set |
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | C++ side: `platformExecuteBlocking` (Android branch) and `nativeDeliverRpcEvent` JNI export |

---

## Input / Output
| | |
|--|--|
| **Input** | JSON request string `{"method", "params"}` from C++. |
| **Output** | JSON response `{"success":true,"data":…}` or `{"success":false,"error":{"code","message"}}`; events as JSON strings to C++. |

---

## Tests
`initIsBlocking`, `startRespectsAwaitResponse`, `logEventFireAndForgetIsFastLane` in `proj.android-studio/app/src/test/kotlin/com/appsflyer/cocos2dx/rpc/BlockingRpcClassificationTest.kt` (classification only). Device E2E: `.github/workflows/android-e2e.yml`.

---

## Known Limitations
- Not a published artifact: integrators copy the `.kt` file into their app module (GAP-007 in `docs/SDK7-Lifecycle.md`).
- A timed-out job keeps running on the single executor, so every later RPC queues behind it.
- Only one Activity owner is tracked; a second launcher Activity instance breaks event delivery (docs require `singleTask`).

---

## Dependencies
```mermaid
flowchart LR
    F006["F-006 · Android Kotlin RPC Bridge"]:::sdkCore
    classDef sdkCore fill:#4C6EF5,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
