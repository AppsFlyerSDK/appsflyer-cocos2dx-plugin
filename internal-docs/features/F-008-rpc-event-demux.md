---
id: F-008
name: RPC Event Demux and Listener Registry
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-005, F-006, F-007]
---

## Business Purpose
Routes native callbacks (conversion data, deep links, session ready) to the C++ handlers the game registered, on the game thread.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When the first `register*Listener` call runs, and on every native event afterwards.

---

## Call Chain
```
native event JSON → appsflyer::rpc::onNativeRpcEventFromBridge(eventJson)    [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → dropped if no handler installed yet (no register*Listener ran)
  → Director null / !isValid() → bufferRpcEvent (max 64, oldest dropped) + ensureDeferredFlushPump
  → postOnGameThread → invokeRegisteredRpcEventHandler (exceptions logged)
ensureRpcEventHandlerInstalled → rpc::setRpcEventHandler(lambda):
  event = extractJsonStringField(json, "event")
  "onSessionReady"                → gListeners.onSessionReady()
  "onConversionDataSuccess"/"…Fail" → onConversionSuccess / onConversionFail(parseConversionEventData)
  "onDeepLinking" / "onDeepLinkReceived" → onDeepLinkingHandler or onDeepLinkingFn(parseDeepLinkEvent)
registerListenerRpc(wire, "{}", install, restore, onComplete): installs the C++ callback, posts the native
  register call on the worker, and restores the previous callback if the native call fails.
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | `onNativeRpcEventFromBridge`, `ListenerRegistry gListeners`, `ensureRpcEventHandlerInstalled`, `registerListenerRpc`, `parseDeepLinkEvent`, `parseConversionEventData` |
| `Classes/AppsFlyer/AppsFlyerDeepLinkData.h` | `DeepLinkData`, `deepLinkStatusFromWire` |

---

## Input / Output
| | |
|--|--|
| **Input** | Event JSON `{"event":…, "data":{…}}` from native. |
| **Output** | Typed C++ callbacks on the game thread. |

---

## Tests
`test_deep_link_register_rollback_on_failure`, `test_decode_conversion_event_payload`, `test_deep_link_status_normalization` in `tests/af-task/AppsFlyerTaskTests.cpp`.

---

## Known Limitations
- Events that arrive before any `register*Listener` call are dropped in C++ (the native buses buffer only until the JNI / C sink is attached).
- Event names are matched with a plain substring search (`"event":"`), which assumes compact JSON with no whitespace or escapes.
- `docs/SDK7-Lifecycle.md` lists nested-JSON parsing in events as a known limitation.

---

## Dependencies
```mermaid
flowchart LR
    F008["F-008 · RPC Event Demux and Listener Registry"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F005["F-005 · JSON Encoding and ValueMap Decoding"]:::sdkCore
    F006["F-006 · Android Kotlin RPC Bridge"]:::sdkCore
    F007["F-007 · iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
    F008 -->|"async RPC transport"| F003
    F008 -->|"AppsFlyerTask completion"| F004
    F008 -->|"parses event data"| F005
    F008 -->|"Android event source"| F006
    F008 -->|"iOS event source"| F007
    classDef sdkCore fill:#4C6EF5,color:#fff
```
