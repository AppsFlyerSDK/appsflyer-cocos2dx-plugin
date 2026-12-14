---
id: F-004
name: AppsFlyerTask Completion and Game-Thread Delivery
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Gives every public call a single, consistent way to report its result on the cocos2d-x thread, so game code never runs on a worker or platform thread.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When the caller passes an `AppsFlyerCompletion` or calls `whenComplete` on the returned task.

---

## Call Chain
```
AppsFlyerTask::whenComplete(cb)                                   [Classes/AppsFlyer/AppsFlyerTask.cpp]
  → AppsFlyerTaskState::addCompletion — if already done, posts cb(snapshot) to the game thread; else queues it
AppsFlyerTaskState::finish(result)  (called on the game thread by executeRpc / registerListenerRpc)
  → marks done, posts every pending cb via appsflyer::detail::postOnGameThread   (one hop per callback)
detail::postOnGameThread(fn)                                        [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → test poster (setGameThreadPosterForTests) | AF_RPC_HEADLESS_TEST: run inline
  → postOnDirectorThread: Director valid → Scheduler::performFunctionInCocosThread(fn)
                          Director null / no scheduler / !isValid() → g_deferredGameThreadWork + ensureDeferredFlushPump()
ensureDeferredFlushPump → Scheduler::schedule(deferredFlushPumpTick, key "appsflyer_rpc_deferred_flush")
  → flushDeferredGameThreadWork (+ rpc::repostDeferredRpcEvents) once Director::isValid()
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/AppsFlyerTask.h` | `AppsFlyerTask` (`whenComplete`, `isDone`) |
| `Classes/AppsFlyer/AppsFlyerTaskState.h` | `AppsFlyerTaskState` (mutex, pending callbacks) |
| `Classes/AppsFlyer/AppsFlyerTask.cpp` | `addCompletion`, `finish` |
| `Classes/AppsFlyer/AppsFlyerResult.h` | `AppsFlyerResult`, `AppsFlyerError`, `AppsFlyerCompletion` |
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | `postOnGameThread`, `postOnDirectorThread`, deferred flush pump |

---

## Input / Output
| | |
|--|--|
| **Input** | A completion callback. |
| **Output** | The callback runs once on the cocos2d-x thread with the final `AppsFlyerResult`. |

---

## Tests
`test_task_completes_on_game_thread` in `tests/af-task/AppsFlyerTaskTests.cpp`.

---

## Known Limitations
- While the engine is paused (`Director::isValid()` false) completions wait for the scheduler pump; if the Director has no scheduler yet, `ensureDeferredFlushPump` cannot schedule and work waits until another post succeeds.
- There is no cancellation and no timeout on the C++ side; the only timeout is the 30 s in each native bridge.

---

## Dependencies
```mermaid
flowchart LR
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    classDef sdkCore fill:#4C6EF5,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
