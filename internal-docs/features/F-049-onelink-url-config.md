---
id: F-049
name: OneLink URL Configuration
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Configures branded OneLink domains, wrapper URLs to resolve, and extra parameters to append to matching deep-link URLs.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Before `start`.

---

## Call Chain
```
AppsFlyerX::setOneLinkCustomDomain(const std::vector<std::string>& domains, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setOneLinkCustomDomain(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setOneLinkCustomDomain", {domains})
       iOS: executeRpc("setOneLinkCustomDomain", {domains})

AppsFlyerX::setResolveDeepLinkURLs(const std::vector<std::string>& urls, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setResolveDeepLinkURLs(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setResolveDeepLinkURLs", {urls})
       iOS: executeRpc("setResolveDeepLinkURLs", {urls})

AppsFlyerX::appendParametersToDeepLinkingURL(const AppendParametersToDeepLinkingURLParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::appendParametersToDeepLinkingURL(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("appendParametersToDeepLinkingURL", {contains, parameters})
       iOS: executeRpc("appendParametersToDeepLinkingURL", {contains, parameters})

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
| **Input** | `setOneLinkCustomDomain`: `const std::vector<std::string>& domains, AppsFlyerCompletion onComplete`<br>`setResolveDeepLinkURLs`: `const std::vector<std::string>& urls, AppsFlyerCompletion onComplete`<br>`appendParametersToDeepLinkingURL`: `const AppendParametersToDeepLinkingURLParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `setOneLinkCustomDomain`: `AppsFlyerTask`; `dataJson` = null<br>`setResolveDeepLinkURLs`: `AppsFlyerTask`; `dataJson` = null<br>`appendParametersToDeepLinkingURL`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- None known beyond the shared transport limits in F-003.

---

## Dependencies
```mermaid
flowchart LR
    F049["F-049 · OneLink URL Configuration"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F049 -->|"async RPC transport"| F003
    F049 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
