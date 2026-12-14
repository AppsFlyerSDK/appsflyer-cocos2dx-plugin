---
id: F-001
name: SDK Initialization (init)
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-003, F-004, F-009]
---

## Business Purpose
Configures the native SDK with the AppsFlyer dev key (and the Apple App ID on iOS). Nothing is attributed without it: `start`, events and the listeners' native side all need an initialized SDK.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Once, on the game thread in `AppDelegate::applicationDidFinishLaunching`, after `registerDeepLinkListener` (and before `start`). The sample (`afqa::startQaSdkFlow` in `Classes/AfQa/AfQaAutoRun.cpp`) runs `registerDeepLinkListener` → `enableDebug` → `setCustomerUserId` → `setCurrencyCode` → `setAdditionalData` → `init`, then registers the conversion and session-ready listeners.

---

## Call Chain
```
AppsFlyerX::init(const InitParams& params, AppsFlyerCompletion onComplete)   [Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h]
  → appsflyer::init(…)   [Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp]
       Android: executeRpc("init", {appId, devKey})
       iOS: executeRpc("initialize", {appId, devKey})

Shared path for every wire call above (F-003):
  executeRpc → detail::postRpcWork (single worker) → rpc::executeBlocking   [Classes/AppsFlyer/AppsFlyerRpc.cpp]
  → Android: JNI AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRpcHandler.execute (af-android-plugin-bridge)
  → iOS: executeRpcBlockingRequest → AppsFlyerCocosRpcBridge.executeRpcBlocking → AppsFlyerRPCBridge.shared.executeJson (AppsFlyerRPC)
  → toAppsFlyerResult → postOnGameThread → AppsFlyerTask completion (F-004)

On the worker, before the init wire call, `executeRpc` sees `isInitWireMethod` ("init" / "initialize") and first runs
  detail::runRpc("setPluginInfo", buildSetPluginInfoParamsJson())   [Classes/AppsFlyer/AppsFlyerRpc.cpp]  (F-009)
  → if that fails, the init task finishes with the setPluginInfo error and init is not sent.
Android: `isBlockingRpc("init")` is true, so the Kotlin bridge refuses it on the main looper (503).
iOS: a successful `initialize` response calls `AppsFlyerCocosRpcBridge.markAttributionBridgeReadyIfSucceeded`
  → `AppsFlyerCocosAttribution.shared.bridgeReady = true` → buffered openURL / user activity are flushed (F-048).
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/generated/AppsFlyerXSchemaMethods.generated.h` | Public `AppsFlyerX` facade (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.h` | Parameter structs and enums (generated) |
| `Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp` | Wire encoders per platform (generated) |
| `schema/appsflyer-plugins-rpc-schema.json` | RPC contract for these methods |
| `Classes/AppDelegate.cpp` | Sample entry: `afqa::startQaSdkFlow()` |
| `Classes/AfQa/AfQaAutoRun.cpp` | Sample init chain (`InitParams` from `af-qa.env`) |
| `docs/SDK7-Lifecycle.md` | Integrator ordering contract |

---

## Input / Output
| | |
|--|--|
| **Input** | `init`: `const InitParams& params, AppsFlyerCompletion onComplete` |
| **Output** | `init`: `AppsFlyerTask`; `dataJson` = null<br>All completions run on the cocos2d-x thread. |

---

## Tests
`test_chain_order_deep_link_before_init`, `test_serial_worker_no_interleaved_init_wire_calls`, `test_set_plugin_info_params_match_metadata` in `tests/af-task/AppsFlyerTaskTests.cpp`; `initIsBlocking` in `proj.android-studio/app/src/test/kotlin/com/appsflyer/cocos2dx/rpc/BlockingRpcClassificationTest.kt`. E2E: E2E-001 `pre_start_apis_complete` (`.af-e2e/test-plan.json`).

---

## Known Limitations
- There is no `#else` branch in the generated `appsflyer::init`: on a platform other than Android / iOS the function returns nothing (undefined behaviour) instead of `unsupportedPlatformTask`.
- `appId` is sent on Android too (where the schema ignores it); it is required on iOS.
- `setPluginInfo` is re-sent before every `init` call, not only the first (docs say "first").

---

## Dependencies
```mermaid
flowchart LR
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F003["F-003 · Async JSON-RPC Transport (executeRpc)"]:::sdkCore
    F004["F-004 · AppsFlyerTask Completion and Game-Thread Delivery"]:::sdkCore
    F009["F-009 · Plugin Metadata Reporting (setPluginInfo)"]:::sdkCore
    F001 -->|"async RPC transport"| F003
    F001 -->|"AppsFlyerTask completion"| F004
    F001 -->|"sends plugin info first"| F009
    classDef sdkCore fill:#4C6EF5,color:#fff
```
