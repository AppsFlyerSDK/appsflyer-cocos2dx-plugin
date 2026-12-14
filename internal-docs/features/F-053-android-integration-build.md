---
id: F-053
name: Android Integration and Build
type: buildAndPackaging
platform: android
status: active
last_verified: 2026-12-14
depends_on: [F-006, F-052]
---

## Business Purpose
Describes how the plugin is compiled into an Android app and which native artifacts it needs.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
At integration and build time.

---

## Call Chain
```
Integrator: copy Classes/AppsFlyer/ (with generated/) + AppsFlyerCocosRpcBridge.kt; patch AppActivity; add Gradle deps
proj.android-studio/app/build.gradle: platform('com.appsflyer:af-android-sdk-bom:7.1.0'), af-android-sdk,
  af-android-plugin-bridge:7.1.0, Kotlin source set src/main/kotlin, JVM tests src/test/kotlin
proj.android-studio/app/jni/Android.mk: AppsFlyerRpc.cpp, AppsFlyerRpcWorker.cpp, AppsFlyerTask.cpp, generated .cpp
CMakeLists.txt (ANDROID branch) for CMake builds; engine: scripts/cocos-fetch-engine.sh (cocos2d-x 4.0)
```

---

## Files
| File | Role |
|------|------|
| `proj.android-studio/app/build.gradle` | Dependencies and source sets |
| `proj.android-studio/app/jni/Android.mk` | ndk-build sources |
| `CMakeLists.txt` | CMake sources |
| `docs/Android-README.md` | Integration checklist and copy manifest |
| `scripts/patch-cocos-android-for-agp8.sh` | AGP 8 engine patch |

---

## Input / Output
| | |
|--|--|
| **Input** | Plugin sources + Gradle config. |
| **Output** | APK with the RPC bridge. |

---

## Tests
CI: `android-unit-tests` and `android-assemble` jobs in `.github/workflows/lint-test-build.yml`.

---

## Known Limitations
- The Kotlin bridge is not published as an AAR (GAP-007).
- R8 must keep the `@JvmStatic` bridge methods (troubleshooting in `docs/Android-README.md`).

---

## Dependencies
```mermaid
flowchart LR
    F053["F-053 · Android Integration and Build"]:::buildAndPackaging
    F006["F-006 · Android Kotlin RPC Bridge"]:::sdkCore
    F052["F-052 · RPC Schema and C++ Codegen"]:::buildAndPackaging
    F053 -->|"ships the Kotlin bridge"| F006
    F053 -->|"compiles generated sources"| F052
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
