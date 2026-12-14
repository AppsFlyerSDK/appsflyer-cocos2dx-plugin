---
id: F-043
name: Conversion Data Listener
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-008]
---

## Business Purpose
Delivers install conversion data (organic / non-organic, media source, campaign) and failures to the game.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Register before `init` / `start` (sample: after `init` succeeds). Callbacks arrive after the first launch request.

---

## Call Chain
```
Hand-written in Classes/AppsFlyer/AppsFlyerRpc.cpp:
appsflyer::registerConversionListener(onSuccess, onFail) → ensureRpcEventHandlerInstalled
  → registerListenerRpc("registerConversionListener", "{}", install, restore)  (rollback on failure)
events onConversionDataSuccess / onConversionDataFail → parseConversionEventData → ValueMap
appsflyer::unregisterConversionListener → clears gListeners.onConversionSuccess/Fail
  → Android: executeRpc("unregisterConversionListener"); iOS: immediateSuccessTask (no native call)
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
| **Input** | `registerConversionListener`: `void (*onSuccess)(cocos2d::ValueMap), void (*onFail)(cocos2d::ValueMap), AppsFlyerCompletion onComplete`<br>`unregisterConversionListener`: `AppsFlyerCompletion onComplete` |
| **Output** | `registerConversionListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>`unregisterConversionListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_decode_conversion_event_payload`, `test_unregister_conversion_clears_cpp_handler` in `tests/af-task/AppsFlyerTaskTests.cpp`. E2E: E2E-003 `install_conversion_received`.

---

## Known Limitations
- Callbacks are plain function pointers (`void(*)(cocos2d::ValueMap)`), so they cannot capture state.
- On iOS, unregister only clears the C++ pointer; the native listener stays registered.

---

## Dependencies
```mermaid
flowchart LR
    F043["F-043 · Conversion Data Listener"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F008["F-008 · RPC Event Demux and Listener Registry"]:::sdkCore
    F043 -->|"async RPC transport"| F003
    F043 -->|"AppsFlyerTask completion"| F004
    F043 -->|"events demuxed here"| F008
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
