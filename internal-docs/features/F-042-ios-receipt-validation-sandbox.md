---
id: F-042
name: iOS Receipt Validation Sandbox
type: purchaseValidation
platform: ios
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-041]
---

## Business Purpose
Sends iOS purchase validation to the App Store sandbox during testing.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `validateAndLogInAppPurchase` in test builds.

---

## Call Chain
```
AppsFlyerX::setUseReceiptValidationSandbox(bool sandbox, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUseReceiptValidationSandbox(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setUseReceiptValidationSandbox", {sandbox})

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
| **Input** | `setUseReceiptValidationSandbox`: `bool sandbox, AppsFlyerCompletion onComplete` |
| **Output** | `setUseReceiptValidationSandbox`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- 501 on Android.

---

## Dependencies
```mermaid
flowchart LR
    F042["F-042 · iOS Receipt Validation Sandbox"]:::purchaseValidation
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F041["F-041 · In-App Purchase Validation"]:::purchaseValidation
    F042 -->|"async RPC transport"| F003
    F042 -->|"AppsFlyerTask completion"| F004
    F042 -->|"configures validation"| F041
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef purchaseValidation fill:#F59F00,color:#fff
```
