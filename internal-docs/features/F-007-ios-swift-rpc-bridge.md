---
id: F-007
name: iOS Swift / Obj-C++ RPC Bridge
type: sdkCore
platform: ios
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Connects the C++ transport to the AppsFlyer iOS RPC framework (`AppsFlyerRPCBridge`) and delivers native events back to C++. Without it no iOS call reaches the SDK.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On every iOS RPC; event pipeline installed in `AppController` before the engine runs.

---

## Call Chain
```
C++ rpc::executeRpcBlockingRequest(requestJson)                     [proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.mm]
  → [AppsFlyerCocosRpcBridge executeRpcBlocking:]                      [proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.swift]
       parse {method, params}; mapWireMethod("init") → "initialize"; buildEnvelope
       AFCocosRPCBridge.executeJson → main actor → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
       DispatchSemaphore.wait(30 s) → default response is 504 "RPC timed out"
       AppsFlyerCocosRpcResponse.normalizeBridgeResponse: {result|error} → {success,data|error}
  (without the generated Swift header: 501 "Swift RPC bridge not linked")
Events: AppController → AppsFlyerCocosRpcBridge.installEventPipeline() before Application::run()
  → AFCocosRPCBridge.setEventHandler → AppsFlyerCocosEventBus.publish (main queue, 64-event buffer)
  → AppsFlyerCocosRpcNativeDeliverEvent(json)  [AppsFlyerCocosRpcBridge.mm] → appsflyer::rpc::onNativeRpcEventFromBridge (F-008)
```

---

## Files
| File | Role |
|------|------|
| `proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.mm` | C-linkage event entry and `executeRpcBlockingRequest` |
| `proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.h` | `AppsFlyerCocosRpcNativeDeliverEvent` declaration |
| `proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.swift` | `AppsFlyerCocosRpcBridge`, `AFCocosRPCBridge`, `AppsFlyerCocosEventBus`, `AppsFlyerCocosRpcResponse` |
| `proj.ios_mac/ios/AppController.mm` | Sample `installEventPipeline` call |
| `proj.ios_mac/ios/AppsFlyerCocos2dX-Bridging-Header.h` | Exposes the C entry to Swift |

---

## Input / Output
| | |
|--|--|
| **Input** | JSON request string from C++. |
| **Output** | Normalised JSON response; events as JSON strings to C++. |

---

## Tests
No unit test; device E2E via `.github/workflows/ios-e2e.yml` and RC smoke.

---

## Known Limitations
- After a timeout, the late completion still writes the captured `responseJson` variable without the lock (a data race with the already-returned value).
- The whole bridge compiles out to a 501 response if `AppsFlyerCocos2dX-Swift.h` is not generated (Swift files missing from the target).
- Every RPC hops to the main thread; a main thread blocked on game work stalls the C++ worker until the 30 s timeout.

---

## Dependencies
```mermaid
flowchart LR
    F007["F-007 · iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
    classDef sdkCore fill:#4C6EF5,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
