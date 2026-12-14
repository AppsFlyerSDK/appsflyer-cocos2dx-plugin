---
id: F-017
name: AppsFlyer UID and Attribution ID
type: privacyAndIdentity
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-001, F-003, F-004]
---

## Business Purpose
Reads the AppsFlyer device ID (for server-to-server calls) and, on Android, the Facebook attribution ID.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
After `init`.

---

## Call Chain
```
`AppsFlyerX::fetchAppsFlyerUID` is the facade name for `appsflyer::getAppsFlyerUID` (wire `getAppsFlyerUID`).

AppsFlyerX::fetchAppsFlyerUID(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::getAppsFlyerUID(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("getAppsFlyerUID", {—})
       iOS: executeRpc("getAppsFlyerUID", {—})

AppsFlyerX::getAttributionId(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::getAttributionId(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("getAttributionId", {—})
       iOS: detail::unsupportedPlatformTask(onComplete) → error 501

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
| **Input** | `fetchAppsFlyerUID`: `AppsFlyerCompletion onComplete`<br>`getAttributionId`: `AppsFlyerCompletion onComplete` |
| **Output** | `fetchAppsFlyerUID`: `AppsFlyerTask`; `dataJson` = string or null<br>`getAttributionId`: `AppsFlyerTask`; `dataJson` = string or null<br>All completions run on the cocos2d-x thread. |

---

## Tests
E2E: E2E-001 `get_appsflyer_uid`. Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list).

---

## Known Limitations
- Result type is `string | null`; `dataJson` is the raw JSON value (quoted string or `null`).
- `getAttributionId` is Android-only.

---

## Dependencies
```mermaid
flowchart LR
    F017["F-017 · AppsFlyer UID and Attribution ID"]:::privacyAndIdentity
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F017 -->|"needs initialized SDK"| F001
    F017 -->|"async RPC transport"| F003
    F017 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
