---
id: F-NNN
name: Feature Name
type: [category]
platform: [platform]
status: active / planned / deprecated / removed
last_verified: YYYY-MM-DD
depends_on: []
---

Metadata rules:

- `type` is one of: `sdkCore`, `privacyAndIdentity`, `measurement`, `purchaseValidation`, `deepLinking`, `buildAndPackaging`.
- `active` means the generated facade reaches a working wire call (or hand-written implementation) today. Use `removed` for API that existed in an earlier major version and is gone. Use `planned` or `deprecated` only when code, schema, CHANGELOG or release evidence supports that state.
- `platform` is exactly `android`, `ios` or `both`. A platform where the generated code returns `unsupportedPlatformTask` (error 501) does not count.
- `depends_on` lists only feature IDs required by the implemented capability or its complete documented workflow. Most API features depend on F-003 (transport) and F-004 (task completion). Do not add thematic similarity or inverse "is used by" relationships. In dependency diagrams, `A --> B` means A depends on B.
- Update `last_verified` only after checking `Classes/AppsFlyer/generated/` (facade and encoders), `Classes/AppsFlyer/AppsFlyerRpc.cpp` for hand-written paths, the schema entry, and the Kotlin / Swift bridges if the feature touches them. A prose-only edit is not implementation verification.

## Business Purpose
Why this feature exists. What the user or product loses if it is removed.

---

## Trigger
When this feature runs. State verified ordering such as before `init`, after `init`, before `start`. If ordering differs by platform, list each platform separately.

---

## Call Chain
```
AppsFlyerX::method(params, onComplete)            [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::method(…)                          [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("<androidWire>", {keys})
       iOS:     executeRpc("<iosWire>", {keys})   |  detail::unsupportedPlatformTask → error 501
  → executeRpc → detail::postRpcWork → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion
```

Take wire methods and keys from the generated `.cpp`, not only from the schema (they can differ, see F-050).

---

## Files
| File | Role |
|------|------|

---

## Input / Output
| | |
|--|--|
| **Input** | Parameter struct or arguments |
| **Output** | `AppsFlyerTask`; what `dataJson` holds; callbacks and the thread they run on |

---

## Tests
Name the test in `tests/af-task/AppsFlyerTaskTests.cpp` or `proj.android-studio/app/src/test/kotlin/com/appsflyer/cocos2dx/rpc/BlockingRpcClassificationTest.kt`, the E2E step in `.af-e2e/test-plan.json`, or say which manual QA button covers it.

---

## Known Limitations
- Limitation — why it exists, what the risk is

---

## Dependencies
```mermaid
flowchart LR
    FXXX["F-XXX · This Feature"]:::typeA -->|"relationship"| FYYY["F-YYY · Other Feature"]:::typeB
    [classDef blocks — one per category used]
```

If `depends_on` is empty, use a standalone node and one line of prose saying why.
