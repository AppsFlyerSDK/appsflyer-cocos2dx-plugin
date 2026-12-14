---
id: F-050
name: User Invite Links
type: deepLinking
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Generates OneLink invite URLs for user-to-user referrals and logs the invite event.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
`setAppInviteOneLink` before generating; `generateInviteLink` when the user shares; `logInvite` after sharing.

---

## Call Chain
```
AppsFlyerX::setAppInviteOneLink(const std::string& oneLinkId, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setAppInviteOneLink(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setAppInviteOneLink", {oneLinkId})
       iOS: executeRpc("setAppInviteOneLink", {oneLinkId})

AppsFlyerX::generateInviteLink(const GenerateInviteLinkParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::generateInviteLink(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("generateInviteLink", {awaitResponse, baseDeepLink})
       iOS: executeRpc("generateInviteLink", {awaitResponse, baseDeepLink})

AppsFlyerX::logInvite(const LogInviteParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::logInvite(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("logInvite", {channel, eventParameters})
       iOS: executeRpc("logInvite", {channel, eventParameters})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

Wire mismatch: the generated encoder writes {"awaitResponse": …, "baseDeepLink": encodeValueMapJson(params.parameters)}.
The schema maps each field of `parameters` to its own top-level wire key (`channel`, `campaign`, `referrerName`,
`referrerImageUrl`, `customerId` (Android) / `referrerCustomerId` (iOS), `baseDeepLink` (string), `brandDomain`, `userParams`).
Cause: tools/af-schema-compiler `wireJsonKeyForPlatform` ignores the mapping `path` and returns the first key whose `from` is "parameters".
Android: `isBlockingRpc("generateInviteLink")` defaults to true (awaitResponse default true).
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
| **Input** | `setAppInviteOneLink`: `const std::string& oneLinkId, AppsFlyerCompletion onComplete`<br>`generateInviteLink`: `const GenerateInviteLinkParams& params, AppsFlyerCompletion onComplete`<br>`logInvite`: `const LogInviteParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `setAppInviteOneLink`: `AppsFlyerTask`; `dataJson` = null<br>`generateInviteLink`: `AppsFlyerTask`; `dataJson` = string<br>`logInvite`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
Manual: QA button in `Classes/HelloWorldScene.cpp` (`HelloWorld` QA action list). No unit test checks the wire shape.

---

## Known Limitations
- `generateInviteLink` sends the whole parameters map under `baseDeepLink`, so channel, campaign, referrer fields and user params do not reach the native link generator as the schema defines.
- Awaited by default; holds the worker until the link is generated or 30 s pass.

---

## Dependencies
```mermaid
flowchart LR
    F050["F-050 · User Invite Links"]:::deepLinking
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F050 -->|"async RPC transport"| F003
    F050 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
