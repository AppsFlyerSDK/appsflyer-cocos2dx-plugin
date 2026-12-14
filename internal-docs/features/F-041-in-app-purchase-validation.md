---
id: F-041
name: In-App Purchase Validation
type: purchaseValidation
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-002, F-003, F-004]
---

## Business Purpose
Validates a store purchase with AppsFlyer and logs it as revenue only if valid.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
After a successful purchase from the store SDK.

---

## Call Chain
```
AppsFlyerX::validateAndLogInAppPurchase(const ValidateAndLogInAppPurchaseParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::validateAndLogInAppPurchase(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("validateAndLogInAppPurchase", {purchaseType, productId, purchaseToken, additionalParameters})
       iOS: executeRpc("validateAndLogInAppPurchase", {product, productId, transaction, transactionId, purchaseType, additionalParameters})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

`InAppPurchaseDetails` differs by platform at compile time: Android {purchaseType, productId, purchaseToken} (flat wire,
`oneTimePurchase` → `one_time_purchase` via resolveTransform_androidPurchaseType); iOS {product:{productId}, transaction:{transactionId, purchaseType}}.
Android: `isBlockingRpc("validateAndLogInAppPurchase")` is true (not allowed on the main looper).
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
| **Input** | `validateAndLogInAppPurchase`: `const ValidateAndLogInAppPurchaseParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `validateAndLogInAppPurchase`: `AppsFlyerTask`; `dataJson` = object<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_validate_purchase_android_wire_transform` in `tests/af-task/AppsFlyerTaskTests.cpp`. Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list).

---

## Known Limitations
- Validation result object is returned only as raw JSON in `dataJson`.
- Blocking: holds the worker until the response or the 30 s timeout.
- Replaces the 6.x `AFSDKXPurchaseDetails` / `AFSDKXValidateAndLogResult` types (F-059).

---

## Dependencies
```mermaid
flowchart LR
    F041["F-041 · In-App Purchase Validation"]:::purchaseValidation
    F002["F-002 · SDK Start"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F041 -->|"needs a started session"| F002
    F041 -->|"async RPC transport"| F003
    F041 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef purchaseValidation fill:#F59F00,color:#fff
```
