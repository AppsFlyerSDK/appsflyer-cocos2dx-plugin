---
id: F-044
name: Unified Deep Link Listener
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-008]
---

## Business Purpose
Delivers direct and deferred deep links (UDL) to the game as `appsflyer::DeepLinkData` (status FOUND / NOT_FOUND / ERROR, error, deep-link map).

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Register first, before `init` (`docs/SDK7-Lifecycle.md`).

---

## Call Chain
```
Hand-written in Classes/AppsFlyer/AppsFlyerRpc.cpp:
appsflyer::registerDeepLinkListener(std::function<void(DeepLinkData)>) → ensureRpcEventHandlerInstalled
  → registerListenerRpc(deepLinkRegisterWireMethod(): Android "subscribeForDeepLink" / iOS "registerDeeplinkListener")
events "onDeepLinking" (Android) / "onDeepLinkReceived" (iOS) → parseDeepLinkEvent → deepLinkStatusFromWire  [Classes/AppsFlyer/AppsFlyerDeepLinkData.h]
appsflyer::unregisterDeepLinkListener → clears handler → Android executeRpc("unsubscribeForDeepLink"); iOS immediateSuccessTask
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
| `Classes/AppsFlyer/AppsFlyerDeepLinkData.h` | `DeepLinkData`, `DeepLinkStatus`, `deepLinkStatusFromWire`, `deepLinkStatusToWire` |
| `Classes/HelloWorldScene.cpp` | Sample `HelloWorld::appendDeepLink` |

---

## Input / Output
| | |
|--|--|
| **Input** | `registerDeepLinkListener`: `std::function<void(appsflyer::DeepLinkData)> onDeepLink, AppsFlyerCompletion onComplete`<br>`unregisterDeepLinkListener`: `AppsFlyerCompletion onComplete` |
| **Output** | `registerDeepLinkListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>`unregisterDeepLinkListener`: `AppsFlyerTask` (registration result); events go to the registered callback<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_deep_link_register_rollback_on_failure`, `test_chain_order_deep_link_before_init`, `test_deep_link_status_normalization`, `test_unregister_deep_link_clears_cpp_handler` in `tests/af-task/AppsFlyerTaskTests.cpp`. E2E: E2E-001 `on_deep_linking_callback`, E2E-002, E2E-003.

---

## Known Limitations
- `deepLinkRegisterWireMethod()` returns `nullptr` on non-mobile platforms and is passed to a `std::string` parameter (crash) instead of returning 501.
- A NOT_FOUND status with a non-empty `deepLink` map is promoted to FOUND.
- On iOS, unregister only clears the C++ handler.

---

## Dependencies
```mermaid
flowchart LR
    F044["F-044 · Unified Deep Link Listener"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F008["F-008 · RPC Event Demux and Listener Registry"]:::sdkCore
    F044 -->|"async RPC transport"| F003
    F044 -->|"AppsFlyerTask completion"| F004
    F044 -->|"events demuxed here"| F008
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
