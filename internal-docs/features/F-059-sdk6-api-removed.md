---
id: F-059
name: SDK 6 API Surface (removed in 7.x)
type: sdkCore
platform: both
status: removed
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Records the 6.x API that 7.x removed, so old references can be mapped to their replacements.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
Never; the API no longer exists.

---

## Call Chain
```
Removed per CHANGELOG.md (7.1.0 BREAKING entries):
  initSdk(), legacy void listener setters (setOn…), AppsFlyerXDeepLinkResult, AppsFlyerXConsent, EmailCryptTypeX,
  AFSDKXPurchaseDetails, AFSDKXValidateAndLogResult, AFXAdRevenueData, vendored native SDKs (now Gradle / SwiftPM)
Removed per docs/Migration-Guide.md: macOS desktop target; Strict is now a link-time SwiftPM product choice
6.x internals no longer in the tree: setAppsFlyerDevKey / setAppleAppID (replaced by InitParams on init),
  AppsFlyerXAndroid / AppsFlyerProxyX / AppsFlyerXApple direct JNI / Obj-C++ layers (replaced by the RPC bridges, F-003, F-006, F-007),
  the Classes/Strict source copy
```

---

## Files
| File | Role |
|------|------|
| `CHANGELOG.md` | 7.1.0 breaking changes |
| `docs/Migration-Guide.md` | 6.x → 7.x mapping |

---

## Input / Output
| | |
|--|--|
| **Input** | — |
| **Output** | — |

---

## Tests
None.

---

## Known Limitations
- Tombstone: kept so older tickets and docs that mention these names resolve to their replacements (F-001, F-018, F-021, F-041, F-043, F-044).

---

## Dependencies
```mermaid
flowchart LR
    F059["F-059 · SDK 6 API Surface (removed in 7.x)"]:::sdkCore
    classDef sdkCore fill:#4C6EF5,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
