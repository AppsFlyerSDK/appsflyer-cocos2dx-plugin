---
id: F-058
name: QA Sample App and E2E Plans
type: buildAndPackaging
platform: both
status: active
last_verified: 2026-12-14
depends_on: [F-001, F-002, F-043, F-044, F-045]
---

## Business Purpose
Provides the app that CI and QA run to prove the plugin works end to end on real devices.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On app launch of the sample (QA flow runs automatically) and in the E2E / smoke workflows.

---

## Call Chain
```
AppDelegate::applicationDidFinishLaunching → afqa::startQaSdkFlow()            [Classes/AppDelegate.cpp]
  → AfQaConfig loads af-qa.env (dev key / app id) → registerDeepLinkListener → enableDebug → setCustomerUserId
     → setCurrencyCode → setAdditionalData → init → registerConversionListener → registerSessionReadyListener
     → onSessionReadyStart → start(true) → launch / purchase / content / custom events, stop/resume, getSdkVersion, fetchAppsFlyerUID
  [Classes/AfQa/AfQaAutoRun.cpp] — logs "[AF_QA]" lines matched by .af-e2e/test-plan.json and .af-smoke/rc-test-plan.json
HelloWorld scene QA buttons call most other APIs                                  [Classes/HelloWorldScene.cpp]
```

---

## Files
| File | Role |
|------|------|
| `Classes/AfQa/AfQaAutoRun.cpp` | Scripted QA flow |
| `Classes/AfQa/AfQaConfig.cpp` | `af-qa.env` loader |
| `Classes/HelloWorldScene.cpp` | QA buttons |
| `.af-e2e/test-plan.json` | E2E-001..006 |
| `.af-smoke/rc-test-plan.json` | SMOKE-001 |
| `docs/QA-E2E.md` | Local E2E guide |
| `docs/snippets/ios-minimal-init.cpp` | Minimal integration snippet |

---

## Input / Output
| | |
|--|--|
| **Input** | `Resources/af-qa.env` credentials (not committed). |
| **Output** | Log lines checked by the E2E runner. |

---

## Tests
Is the E2E harness.

---

## Known Limitations
- `Classes/AfQa/` sits inside `Classes/`, next to the plugin sources integrators copy; only `Classes/AppsFlyer/` should be copied.
- `.af-e2e/test-plan.json` `_meta.description` still describes the Cordova plugin.
- `docs/snippets/ios-minimal-init.cpp` uses the local `init` inside a capture-less lambda, which does not compile.

---

## Dependencies
```mermaid
flowchart LR
    F058["F-058 · QA Sample App and E2E Plans"]:::buildAndPackaging
    F001["F-001 · SDK Initialization (init)"]:::sdkCore
    F002["F-002 · SDK Start"]:::sdkCore
    F043["F-043 · Conversion Data Listener"]:::deepLinking
    F044["F-044 · Unified Deep Link Listener"]:::deepLinking
    F045["F-045 · Session Ready Listener"]:::deepLinking
    F058 -->|"runs init"| F001
    F058 -->|"runs start"| F002
    F058 -->|"registers conversion listener"| F043
    F058 -->|"registers UDL listener"| F044
    F058 -->|"starts in session-ready"| F045
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
    classDef buildAndPackaging fill:#7048E8,color:#fff
```
