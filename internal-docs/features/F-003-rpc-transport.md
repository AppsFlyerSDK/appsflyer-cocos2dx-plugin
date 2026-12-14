---
id: F-003
name: Async JSON-RPC Transport (executeRpc)
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-005, F-006, F-007]
---

## Business Purpose
Every public call goes through this layer. It moves the native call off the game thread, keeps calls in order, and brings the result back to the game thread.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On every `AppsFlyerX` / `appsflyer::` call that has a wire method on the current platform.

---

## Call Chain
```
appsflyer::<method>(...) builds paramsJson                         [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
  → appsflyer::executeRpc(wireMethod, paramsJson, onComplete)        [Classes/AppsFlyer/AppsFlyerRpc.cpp]
       creates AppsFlyerTaskState, registers onComplete
       → detail::postRpcWork(job)                                     [Classes/AppsFlyer/AppsFlyerRpcWorker.cpp]
            RpcWorkQueue::runLoop — one detached std::thread, FIFO deque
            (if the queue refuses the job → error 503 "AppsFlyer RPC worker is unavailable")
       job: [init only] runRpc("setPluginInfo", …)  (F-009)
            → detail::runRpc → rpc::executeBlocking(method, paramsJson)
                 → detail::invokeRpcTestHook when setRpcExecutorForTests is active (headless tests)
                 → rpc::platformExecuteBlocking
                      Android: JniHelper::getStaticMethodInfo("com/appsflyer/cocos2dx/rpc/AppsFlyerCocosRpcBridge",
                               "executeRpcBlocking", "(Ljava/lang/String;)Ljava/lang/String;")
                               request = buildRequestJson → {"method":…, "params":…}            (F-006)
                      iOS:     rpc::executeRpcBlockingRequest(request)   [proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.mm]  (F-007)
                      other:   RpcResult{success=false, errorCode=501}
                 success = response contains "\"success\":true"; otherwise errorCode=500, errorMessage=response
            → detail::toAppsFlyerResult(rpc)   (unwraps "data")
            → detail::postOnGameThread([state, result]{ state->finish(result); })   (F-004)

Methods with no wire call on the current platform return detail::unsupportedPlatformTask (error 501,
"RPC supported on Android/iOS only"); iOS-side no-op unregisters return detail::immediateSuccessTask.
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/AppsFlyerRpc.h` | `appsflyer::executeRpc`, `rpc::RpcResult`, `detail::` helpers and test hooks |
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | `executeRpc`, `runRpc`, `rpc::executeBlocking`, `platformExecuteBlocking`, `toAppsFlyerResult`, `unsupportedPlatformTask` |
| `Classes/AppsFlyer/AppsFlyerRpcWorker.h` | `detail::postRpcWork` declaration |
| `Classes/AppsFlyer/AppsFlyerRpcWorker.cpp` | Single-thread FIFO `RpcWorkQueue` |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp` | Every public method ends in `executeRpc` |

---

## Input / Output
| | |
|--|--|
| **Input** | Wire method name and a JSON object string of parameters. |
| **Output** | `AppsFlyerTask`; its completion receives `AppsFlyerResult` (`success`, `dataJson` = unwrapped `data`, `hasError`, `error.code` / `error.message`) on the game thread. |

---

## Tests
`test_task_completes_on_game_thread`, `test_serial_worker_no_interleaved_init_wire_calls`, `test_rpc_envelope_data_unwrap` in `tests/af-task/AppsFlyerTaskTests.cpp` (with `detail::setRpcExecutorForTests`). The JNI / Obj-C++ legs are exercised only by device E2E (`.af-e2e/test-plan.json`).

---

## Known Limitations
- Error codes from the native bridges are lost: `platformExecuteBlocking` always sets `errorCode = 500` and puts the whole response JSON in `errorMessage`, so callers never see the bridges' 400 / 503 / 504 or native codes in `AppsFlyerResult.error.code`.
- Success is detected by substring search for `"success":true` anywhere in the response, not by parsing the envelope.
- One worker thread serialises every call; a blocking call (init, awaited start / invite link, purchase validation) delays all later calls by up to the 30 s bridge timeout.
- The worker thread is detached and never stopped (`stopping` is never set).

---

## Dependencies
```mermaid
flowchart LR
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F005["F-005 · JSON Encoding and ValueMap Decoding"]:::sdkCore
    F006["F-006 · Android Kotlin RPC Bridge"]:::sdkCore
    F007["F-007 · iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
    F003 -->|"encodes params / parses envelope"| F005
    F003 -->|"Android native endpoint"| F006
    F003 -->|"iOS native endpoint"| F007
    classDef sdkCore fill:#4C6EF5,color:#fff
```
