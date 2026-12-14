---
id: F-056
name: CI: Lint, Test & Build
type: buildAndPackaging
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-052, F-055]
---

## Business Purpose
Blocks pull requests that break version consistency, headless tests, Android / iOS builds or codegen parity.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On pull requests to `master` and `releases/**`.

---

## Call Chain
```
.github/workflows/lint-test-build.yml (PRs to master / releases/**, paths-ignore **.md, docs/**, internal-docs/**; also workflow_call)
  verify-version-consistency → scripts/verify-version-consistency.sh
  headless-cpp-tests        → scripts/run-af-task-tests.sh (tests/af-task, AF_RPC_HEADLESS_TEST, CC_PLATFORM_ANDROID stubs)
  android-unit-tests        → ./gradlew :AppsFlyerCocos2dX:testDebugUnitTest
  android-assemble          → ./gradlew -PPROP_APP_ABI=x86 :AppsFlyerCocos2dX:assembleDebug
  ios-build                 → cmake -GXcode (iOS sim) + setup-ios-spm.sh + xcodebuild
  schema-codegen-parity     → scripts/verify-schema-codegen.sh
```

---

## Files
| File | Role |
|------|------|
| `.github/workflows/lint-test-build.yml` | Workflow |
| `tests/af-task/CMakeLists.txt` | Headless test build |
| `tests/af-task/stubs/` | cocos2d / JNI stubs |
| `.github/actions/cocos-engine-cache` | Engine cache action |

---

## Input / Output
| | |
|--|--|
| **Input** | PR. |
| **Output** | Check results. |

---

## Tests
Is the test infrastructure.

---

## Known Limitations
- Headless tests compile only the Android branches (`CC_TARGET_PLATFORM=CC_PLATFORM_ANDROID`); iOS encoders are covered only by `ios-build` and E2E.
- No linter or formatter job despite the workflow name.

---

## Dependencies
```mermaid
flowchart LR
    F056["F-056 · CI: Lint, Test & Build"]:::buildAndPackaging
    F052["F-052 · RPC Schema and C++ Codegen"]:::buildAndPackaging
    F055["F-055 · Version Pins and Consistency Check"]:::buildAndPackaging
    F056 -->|"codegen parity"| F052
    F056 -->|"version check"| F055
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
