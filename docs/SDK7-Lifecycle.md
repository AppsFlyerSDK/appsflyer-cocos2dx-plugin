# Cocos2d-x lifecycle and AppsFlyer SDK 7

Integrator flow for **schema-generated** `AppsFlyerX` (`AppsFlyerTask` + `whenComplete`). Upgrading from **plugin 6.x**? See [Migration-Guide.md](Migration-Guide.md).

**Platforms:** Android and iOS only (macOS desktop is not supported on plugin 7.x).

---

## 1. Native entry hooks

| Platform | Hook |
|----------|------|
| **Android** | `AppActivity.onCreate` → `AppsFlyerCocosRpcBridge.onActivityCreated(this)` **before** `super.onCreate()` |
| **iOS** | `AppController` → `installEventPipeline` + `AppsFlyerCocosAttribution` URL hooks **before** `Application::run()` |

iOS file copy, SwiftPM, checklist, and Xcode settings: [iOS-README.md](iOS-README.md).

### iOS startup timeline (Cocos2d-x)

Two layers run in order — native (UIKit) first, then Cocos game code:

```mermaid
sequenceDiagram
    participant UI as AppController.mm (UIKit)
    participant Pipe as AppsFlyerCocosRpcBridge
    participant Cocos as Application::run()
    participant Game as AppDelegate.cpp (C++)
    participant AF as AppsFlyerX / native RPC

    UI->>Pipe: installEventPipeline()
    UI->>UI: handleLaunchOptions (immediate)
    Note over UI: openURL / continueUserActivity buffer until init
    UI->>Cocos: run()
    Cocos->>Game: applicationDidFinishLaunching()
    Game->>AF: registerDeepLinkListener → init → …
    AF-->>Pipe: initialize success → bridgeReady
    Pipe-->>UI: flush buffered deep links
    AF-->>Game: whenComplete (game thread)
    Game->>AF: registerSessionReadyListener
  Note over AF,Game: session-ready callback
    Game->>AF: start()
```

- **`installEventPipeline`** must run **before** `run()` so inbound `rpcEvent` callbacks can reach C++.
- **`init` / `start`** run later on the **game thread** inside `applicationDidFinishLaunching()` (not in `AppController.mm`).
- Minimal C++ example: [`snippets/ios-minimal-init.cpp`](snippets/ios-minimal-init.cpp) (full QA: `Classes/AppDelegate.cpp`).

---

## 2. Recommended startup order (sample: `Classes/AppDelegate.cpp`)

On the **game thread** during `applicationDidFinishLaunching()`:

1. Optional schema calls (`stop`, `setPartnerData`, …).
2. **`registerDeepLinkListener`** → **`enableDebug(true)`** → **`init(InitParams)`** (nested `whenComplete`).
3. **`registerConversionListener`** → **`registerSessionReadyListener`**.
4. In session-ready callback → **`start(awaitResponse)`** / **`logEvent`**.

Use **`registerDeepLinkListener`**, **`registerConversionListener`**, and **`registerSessionReadyListener`** — not ad hoc listener setters outside the generated API.

**Internal:** `setPluginInfo` runs automatically on the worker immediately before the first `init` / `initialize` RPC.

---

## 3. Threading

| Path | Android | iOS |
|------|---------|-----|
| Outbound RPC | Single **serial RPC worker** (`AppsFlyerRpcWorker`) → JNI `executeRpcBlocking` on one JVM thread (Android) | Same worker → Obj‑C++/Swift bridge |
| `AppsFlyerTask.whenComplete` | Cocos GLFW thread when `Director::isValid()`; otherwise queued and flushed automatically when the director is valid again | Same |
| Inbound `rpcEvent` (listeners) | Native bridge may run on the UI thread (Android `EventBus` / iOS UIKit); **app callbacks** run on the **Cocos GLFW thread** when `Director` is valid; otherwise buffered and replayed via the scheduler pump | Same |

**Foreground / background:** While the engine is paused (`Director` not valid), RPC completions and listener events are queued. The plugin schedules a lightweight **Director scheduler pump** to drain that work on the first frame where `Director::isValid()` is true — **no `AppDelegate` hook required**; resume the engine as usual (`startAnimation()` in the sample).

**Concurrency:** Outbound API calls (`executeRpc`, listener register/unregister) are **FIFO-serialized** on one C++ RPC worker (and one Android executor queue). Completions may still interleave on the game thread in wall-clock order, but native wire order matches enqueue order. Slow blocking RPCs (e.g. `init`, awaited `start`) block later calls in that queue — same as a single-lane bridge.

---

## 4. Events

Native emits JSON on `rpcEvent`. C++ demuxes by top-level `"event"` and parses `"data"` into:

- Conversion success/fail → `cocos2d::ValueMap`
- Deep link → `appsflyer::DeepLinkData` (`status` → FOUND / NOT_FOUND / ERROR, optional `error`, `deepLink` map)

---

## 5. Limitations

- **GAP-007:** Android RPC Kotlin remains in the sample app module (not a published AAR).
- **Android warm-start deep links:** sample `AppActivity` uses **`singleTask`**, `onNewIntent` + `setIntent`, and **`AppsFlyerCocosRpcBridge.forwardViewIntentIfPresent`** (`performDeepLinking` for VIEW intents). See [`QA-E2E.md`](QA-E2E.md).
- **iOS deep links:** sample `AppController` forwards `handleLaunchOptions` / `openURL` / `continueUserActivity` into `AppsFlyerCocosAttribution` (buffer until successful `initialize` RPC). UIScene-only hosts may need extra scene delegates (not in sample).
- Nested JSON in event payloads may require future parser hardening.

---

## 6. File map

| Concern | Location |
|---------|----------|
| Sample chain | `Classes/AppDelegate.cpp` |
| Public API | `Classes/AppsFlyer/AppsFlyerX.h` + `generated/*` |
| Transport | `Classes/AppsFlyer/AppsFlyerRpc.{h,cpp}`, `AppsFlyerRpcWorker.{h,cpp}` |
| Codegen | `schema/`, `scripts/codegen/run.sh`, `tools/af-schema-compiler/` |
| Android bridge | `proj.android-studio/.../AppsFlyerCocosRpcBridge.kt` |
| iOS bridge | `proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.*`, `AppsFlyerCocosAttribution.swift` |