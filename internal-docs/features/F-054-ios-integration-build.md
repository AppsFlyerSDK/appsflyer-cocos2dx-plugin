---
id: F-054
name: iOS Integration and Build
type: buildAndPackaging
platform: ios
status: active
last_verified: 2026-12-14
depends_on: [F-007, F-052]
---

## Business Purpose
Describes how the plugin is compiled into an iOS app and which native frameworks it needs.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
At integration and build time.

---

## Call Chain
```
Integrator: copy Classes/AppsFlyer/ + proj.ios_mac/ios/rpc/* + SwiftBridge.swift + bridging header; patch AppController
CMakeLists.txt (APPLE AND IOS): Swift sources, bridging header, include proj.ios_mac/ios/rpc
scripts/setup-ios-spm.sh <build-dir> → scripts/ios/inject_spm_into_xcodeproj.py adds SwiftPM packages
  AppsFlyerRPC (appsflyer-apple-rpc) + AppsFlyerLib-Static (AppsFlyerFramework-Static), pins in version/ios-spm-versions.json
macOS desktop: CMake FATAL_ERROR ("not supported in SDK 7")
```

---

## Files
| File | Role |
|------|------|
| `CMakeLists.txt` | iOS target setup |
| `scripts/setup-ios-spm.sh` | SwiftPM injection |
| `scripts/ios/inject_spm_into_xcodeproj.py` | Xcode project patcher |
| `version/ios-spm-versions.json` | SPM pins |
| `docs/iOS-README.md` | Integration checklist and copy manifest |

---

## Input / Output
| | |
|--|--|
| **Input** | Plugin sources + SPM pins. |
| **Output** | iOS app with AppsFlyerRPC + AppsFlyerLib-Static. |

---

## Tests
CI: `ios-build` job in `.github/workflows/lint-test-build.yml`.

---

## Known Limitations
- `setup-ios-spm.sh` must be re-run after every `cmake -B`.
- Strict (no-IDFA) binaries are not pinned or smoke-tested here.

---

## Dependencies
```mermaid
flowchart LR
    F054["F-054 · iOS Integration and Build"]:::buildAndPackaging
    F007["F-007 · iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
    F052["F-052 · RPC Schema and C++ Codegen"]:::buildAndPackaging
    F054 -->|"ships the Swift bridge"| F007
    F054 -->|"compiles generated sources"| F052
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
