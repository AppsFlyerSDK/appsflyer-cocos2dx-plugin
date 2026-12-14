---
id: F-047
name: Android Deep Link Intent Forwarding
type: deepLinking
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-006, F-044]
---

## Business Purpose
Forwards Android App Links / deep-link intents that open the Activity to the SDK, so direct deep links reach the UDL listener.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When the launcher Activity is created or receives `onNewIntent` with `ACTION_VIEW`.

---

## Call Chain
```
AppActivity.onCreate → AppsFlyerCocosRpcBridge.forwardViewIntentIfPresent(getIntent())   [proj.android-studio/…/AppActivity.java]
AppActivity.onNewIntent → setIntent(intent) → forwardViewIntentIfPresent(intent)
  → ACTION_VIEW only → rpcExecutor.execute { handler().execute(buildRpcRequest("performDeepLinking", {"url": …})) }
       [proj.android-studio/…/AppsFlyerCocosRpcBridge.kt]
  → UDL event → onDeepLinking → C++ listener (F-044)
```

---

## Files
| File | Role |
|------|------|
| `proj.android-studio/app/src/org/cocos2dx/cpp/AppActivity.java` | Sample Activity |
| `proj.android-studio/app/src/main/kotlin/com/appsflyer/cocos2dx/rpc/AppsFlyerCocosRpcBridge.kt` | `forwardViewIntentIfPresent` |
| `proj.android-studio/app/AndroidManifest.xml` | `singleTask` launcher and VIEW intent filters |
| `docs/Android-README.md` | Integration steps |

---

## Input / Output
| | |
|--|--|
| **Input** | Android `Intent` with `ACTION_VIEW`. |
| **Output** | Native `performDeepLinking`; result on the UDL listener. |

---

## Tests
E2E: E2E-002 (`deeplink_found`, `deeplink_value_bg`).

---

## Known Limitations
- Requires `android:launchMode="singleTask"`; `Cocos2dxActivity` does not call `setIntent` itself.
- Bypasses the C++ worker: runs on the Kotlin executor directly, so it can interleave with queued C++ calls.

---

## Dependencies
```mermaid
flowchart LR
    F047["F-047 · Android Deep Link Intent Forwarding"]:::deepLinking
    F006["F-006 · Android Kotlin RPC Bridge"]:::sdkCore
    F044["F-044 · Unified Deep Link Listener"]:::deepLinking
    F047 -->|"forwards through the Kotlin bridge"| F006
    F047 -->|"results reach the UDL listener"| F044
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
