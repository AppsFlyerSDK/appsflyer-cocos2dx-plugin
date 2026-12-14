---
id: F-040
name: In-App Event Name Constants
type: measurement
platform: both
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Gives game code the standard AppsFlyer event names and parameter keys so events match dashboards and partner postbacks.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
At compile time, when the game builds `LogEventParams`.

---

## Call Chain
```
#define AFEvent… / AFEventParam… string macros                  [Classes/AppsFlyer/AppsFlyerXMacro.h]
  used as LogEventParams::eventName / eventValues keys → logEvent (F-030)
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/AppsFlyerXMacro.h` | SDK 7.x event names and parameter keys |

---

## Input / Output
| | |
|--|--|
| **Input** | — |
| **Output** | Compile-time string constants. |

---

## Tests
None (constants).

---

## Known Limitations
- Ad-revenue parameter keys were removed; use `LogAdRevenueParams` (F-033).
- Kept in sync with the native SDKs by hand.

---

## Dependencies
```mermaid
flowchart LR
    F040["F-040 · In-App Event Name Constants"]:::measurement
    classDef measurement fill:#E8590C,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
