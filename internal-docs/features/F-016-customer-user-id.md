---
id: F-016
name: Customer User ID
type: privacyAndIdentity
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Associates the app's own user ID with AppsFlyer data so attribution can be joined with internal data.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `init` / `start` to include it on the install; any time afterwards.

---

## Call Chain
```
AppsFlyerX::setCustomerUserId(const std::string& customerId, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setCustomerUserId(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setCustomerUserId", {customerId})
       iOS: executeRpc("setCustomerUserId", {customerId})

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
| **Input** | `setCustomerUserId`: `const std::string& customerId, AppsFlyerCompletion onComplete` |
| **Output** | `setCustomerUserId`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
E2E: E2E-005 (`set_customer_user_id_logged`, `user_id_in_payload`).

---

## Known Limitations
- No getter on the C++ API.

---

## Dependencies
```mermaid
flowchart LR
    F016["F-016 · Customer User ID"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F016 -->|"async RPC transport"| F003
    F016 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
