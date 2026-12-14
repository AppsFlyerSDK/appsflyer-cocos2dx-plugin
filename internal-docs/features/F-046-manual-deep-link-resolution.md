---
id: F-046
name: Manual and Deferred Deep Link Resolution
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-044]
---

## Business Purpose
Lets the app resolve a URL it received itself, trigger or disable deferred deep linking, and set the UDL timeout.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
`disableAutomaticDeferredDeepLink` / `setDeepLinkTimeout` before `start`; `performDeepLinking` when the app owns the link.

---

## Call Chain
```
AppsFlyerX::performDeepLinking(const PerformDeepLinkingParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::performDeepLinking(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("performDeepLinking", {shouldTriggerSession, url})
       iOS: executeRpc("performDeepLinking", {shouldTriggerSession, url})

AppsFlyerX::performDeferredDeepLinking(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::performDeferredDeepLinking(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("performDeferredDeepLinking", {—})
       iOS: executeRpc("performDeferredDeepLinking", {—})

AppsFlyerX::disableAutomaticDeferredDeepLink(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::disableAutomaticDeferredDeepLink(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("disableAutomaticDeferredDeepLink", {—})
       iOS: executeRpc("disableAutomaticDeferredDeepLink", {—})

AppsFlyerX::setDeepLinkTimeout(int64_t timeout, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setDeepLinkTimeout(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setDeepLinkTimeout", {timeout})
       iOS: executeRpc("setDeepLinkTimeout", {timeout})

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
| **Input** | `performDeepLinking`: `const PerformDeepLinkingParams& params, AppsFlyerCompletion onComplete`<br>`performDeferredDeepLinking`: `AppsFlyerCompletion onComplete`<br>`disableAutomaticDeferredDeepLink`: `AppsFlyerCompletion onComplete`<br>`setDeepLinkTimeout`: `int64_t timeout, AppsFlyerCompletion onComplete` |
| **Output** | `performDeepLinking`: `AppsFlyerTask`; `dataJson` = null<br>`performDeferredDeepLinking`: `AppsFlyerTask`; `dataJson` = null<br>`disableAutomaticDeferredDeepLink`: `AppsFlyerTask`; `dataJson` = null<br>`setDeepLinkTimeout`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`). The Android intent path (F-047) is covered by E2E-002.

---

## Known Limitations
- Results arrive on the UDL listener, not in the task's `dataJson`.

---

## Dependencies
```mermaid
flowchart LR
    F046["F-046 · Manual and Deferred Deep Link Resolution"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F044["F-044 · Unified Deep Link Listener"]:::deepLinking
    F046 -->|"async RPC transport"| F003
    F046 -->|"AppsFlyerTask completion"| F004
    F046 -->|"results arrive on the UDL listener"| F044
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
