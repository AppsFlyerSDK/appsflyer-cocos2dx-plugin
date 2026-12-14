---
id: F-051
name: Facebook Deferred App Links
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Lets the SDK collect Facebook deferred app links (needs the Facebook SDK) or receive one fetched by the app (iOS).

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::enableFacebookDeferredApplinks(bool isEnabled, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::enableFacebookDeferredApplinks(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("enableFacebookDeferredApplinks", {isEnabled})
       iOS: executeRpc("enableFacebookDeferredApplinks", {isEnabled})

AppsFlyerX::setFacebookDeferredAppLink(const std::string& url, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setFacebookDeferredAppLink(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: detail::unsupportedPlatformTask(onComplete) → error 501
       iOS: executeRpc("setFacebookDeferredAppLink", {url})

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
| **Input** | `enableFacebookDeferredApplinks`: `bool isEnabled, AppsFlyerCompletion onComplete`<br>`setFacebookDeferredAppLink`: `const std::string& url, AppsFlyerCompletion onComplete` |
| **Output** | `enableFacebookDeferredApplinks`: `AppsFlyerTask`; `dataJson` = null<br>`setFacebookDeferredAppLink`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- `setFacebookDeferredAppLink` is iOS-only.

---

## Dependencies
```mermaid
flowchart LR
    F051["F-051 · Facebook Deferred App Links"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F051 -->|"async RPC transport"| F003
    F051 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
