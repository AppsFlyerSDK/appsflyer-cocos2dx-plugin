---
id: F-014
name: SDK Version
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Reads the native SDK version string for diagnostics and support.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Any time.

---

## Call Chain
```
AppsFlyerX::getSdkVersion(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::getSdkVersion(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("getSdkVersion", {—})
       iOS: executeRpc("getSdkVersion", {—})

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
| **Input** | `getSdkVersion`: `AppsFlyerCompletion onComplete` |
| **Output** | `getSdkVersion`: `AppsFlyerTask`; `dataJson` = string<br>All completions run on the cocos2d-x thread. |

---

## Tests
E2E: E2E-001 `get_sdk_version`. Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list).

---

## Known Limitations
- Returns the native SDK version, not the plugin version (`kAppsFlyerPluginVersion`).

---

## Dependencies
```mermaid
flowchart LR
    F014["F-014 · SDK Version"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F014 -->|"async RPC transport"| F003
    F014 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
```
