---
id: F-021
name: User PII (email, phone, names, Facebook login)
type: privacyAndIdentity
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004]
---

## Business Purpose
Sends user identifiers for advanced matching, and clears them on sign-out.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Any time after the user signs in; `clearUserPii` on sign-out.

---

## Call Chain
```
AppsFlyerX::setUserEmail(const std::string& email, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUserEmail(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setUserEmail", {email})
       iOS: executeRpc("setUserEmail", {email})

AppsFlyerX::setUserPhone(const SetUserPhoneParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUserPhone(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setUserPhone", {countryCode, phoneNumber})
       iOS: executeRpc("setUserPhone", {countryCode, phoneNumber})

AppsFlyerX::setUserFirstName(const std::string& firstName, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUserFirstName(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setUserFirstName", {firstName})
       iOS: executeRpc("setUserFirstName", {firstName})

AppsFlyerX::setUserLastName(const std::string& lastName, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUserLastName(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setUserLastName", {lastName})
       iOS: executeRpc("setUserLastName", {lastName})

AppsFlyerX::setUserFbLoginId(const std::string& fbLoginId, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::setUserFbLoginId(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("setUserFbLoginId", {fbLoginId})
       iOS: executeRpc("setUserFbLoginId", {fbLoginId})

AppsFlyerX::clearUserPii(AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::clearUserPii(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("clearUserPii", {—})
       iOS: executeRpc("clearUserPii", {—})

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
| **Input** | `setUserEmail`: `const std::string& email, AppsFlyerCompletion onComplete`<br>`setUserPhone`: `const SetUserPhoneParams& params, AppsFlyerCompletion onComplete`<br>`setUserFirstName`: `const std::string& firstName, AppsFlyerCompletion onComplete`<br>`setUserLastName`: `const std::string& lastName, AppsFlyerCompletion onComplete`<br>`setUserFbLoginId`: `const std::string& fbLoginId, AppsFlyerCompletion onComplete`<br>`clearUserPii`: `AppsFlyerCompletion onComplete` |
| **Output** | `setUserEmail`: `AppsFlyerTask`; `dataJson` = null<br>`setUserPhone`: `AppsFlyerTask`; `dataJson` = null<br>`setUserFirstName`: `AppsFlyerTask`; `dataJson` = null<br>`setUserLastName`: `AppsFlyerTask`; `dataJson` = null<br>`setUserFbLoginId`: `AppsFlyerTask`; `dataJson` = null<br>`clearUserPii`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
No headless C++ or JVM unit test targets this method; the wire encoding is covered only by the CI codegen-parity check (`scripts/verify-schema-codegen.sh`).

---

## Known Limitations
- Hashing behaviour is decided by the native SDK; the plugin sends the raw strings.
- Replaces the 6.x `setUserEmails` + `EmailCryptTypeX` API (F-059).

---

## Dependencies
```mermaid
flowchart LR
    F021["F-021 · User PII (email, phone, names, Facebook login)"]:::privacyAndIdentity
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F021 -->|"async RPC transport"| F003
    F021 -->|"AppsFlyerTask completion"| F004
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
```
