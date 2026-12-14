---
id: F-048
name: iOS UIKit Deep Link Forwarding and Buffer
type: deepLinking
platform: ios
status: active
last_verified: 2026-12-14
depends_on: [F-001, F-007, F-044]
---

## Business Purpose
Forwards iOS URL schemes and Universal Links to the SDK, holding them until the SDK has been initialized so early links are not lost.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
When UIKit delivers launch options, `openURL` or `continueUserActivity` to `AppController`.

---

## Call Chain
```
AppController didFinishLaunching → [AppsFlyerCocosAttribution shared] handleLaunchOptions: (forwarded immediately)
AppController application:openURL:options: → handleOpen:options:            [proj.ios_mac/ios/AppController.mm]
AppController continueUserActivity:         → continueUserActivity:restorationHandler:
  → AppsFlyerCocosAttribution: buffers the URL / NSUserActivity while bridgeReady == false   [proj.ios_mac/ios/rpc/AppsFlyerCocosAttribution.swift]
  → AppsFlyerLib.shared().handleOpen / continue once bridgeReady
bridgeReady = true ← AppsFlyerCocosRpcBridge.markAttributionBridgeReadyIfSucceeded (successful "initialize")
```

---

## Files
| File | Role |
|------|------|
| `proj.ios_mac/ios/rpc/AppsFlyerCocosAttribution.swift` | `AppsFlyerCocosAttribution` |
| `proj.ios_mac/ios/AppController.mm` | Sample UIKit hooks (+ `-deepLinkURL` simulator replay) |
| `proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.swift` | `markAttributionBridgeReadyIfSucceeded` |

---

## Input / Output
| | |
|--|--|
| **Input** | UIKit launch options, URLs and user activities. |
| **Output** | Native AppsFlyerLib link handling; result on the UDL listener. |

---

## Tests
E2E: E2E-002 / E2E-003 on iOS (`.github/workflows/ios-e2e.yml`).

---

## Known Limitations
- Only the latest pending URL and the latest user activity are kept; earlier ones are overwritten.
- Calls `AppsFlyerLib` directly (schema methods `handleOpenUrl` / `continueUserActivity` are internal), not through RPC.
- UIScene-based apps need their own scene-delegate forwarding (not in the sample).

---

## Dependencies
```mermaid
flowchart LR
    F048["F-048 · iOS UIKit Deep Link Forwarding and Buffer"]:::deepLinking
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F007["F-007 · iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
    F044["F-044 · Unified Deep Link Listener"]:::deepLinking
    F048 -->|"flushed after initialize succeeds"| F001
    F048 -->|"bridgeReady set by the Swift bridge"| F007
    F048 -->|"results reach the UDL listener"| F044
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```
