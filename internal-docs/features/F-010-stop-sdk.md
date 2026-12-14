---
id: F-010
name: Stop / Resume SDK
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Lets the app stop all SDK traffic (for example on user opt-out) and resume later, and query the current state.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Any time; the sample runs `stop(true)` → suppressed `logEvent` → `stop(false)` → `logEvent` in `Classes/AfQa/AfQaAutoRun.cpp`.

---

## Call Chain
```
AppsFlyerX::stop(bool shouldStop, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::stop(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("stop", {shouldStop})
       iOS: executeRpc("stop", {shouldStop})

AppsFlyerX::isStopped(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::isStopped(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("isStopped", {—})
       iOS: executeRpc("isStopped", {—})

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
| **Input** | `stop`: `bool shouldStop, AppsFlyerCompletion onComplete`<br>`isStopped`: `AppsFlyerCompletion onComplete` |
| **Output** | `stop`: `AppsFlyerTask`; `dataJson` = null<br>`isStopped`: `AppsFlyerTask`; `dataJson` = boolean<br>All completions run on the cocos2d-x thread. |

---

## Tests
E2E: E2E-006 (`stop_true_logged`, `suppressed_event_no_http`, `resumed_event_http_200`).

---

## Known Limitations
- The stop state persists in the native SDK across launches; the plugin keeps no C++ copy.

---

## Dependencies
```mermaid
flowchart LR
    F010["F-010 · Stop / Resume SDK"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F010 -->|"async RPC transport"| F003
    F010 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
```
