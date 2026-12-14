---
id: F-005
name: JSON Encoding and ValueMap Decoding
type: sdkCore
platform: both
status: active
last_verified: 2026-12-14
depends_on: []
---

## Business Purpose
Turns C++ parameter structs into the JSON the native bridges expect and turns native JSON (results, conversion data, deep links) back into `cocos2d::ValueMap`.

> TODO: enrich from product specs — provide a Notion database URL and re-run Phase 4 to fill this automatically.

---

## Trigger
On every RPC (parameter encoding, response unwrapping) and every native event.

---

## Call Chain
```
Outbound (generated code):
  detail::escapeJsonString / encodeJsonNumber (std::locale::classic, precision 17) / encodeJsonInt64
  detail::encodeStringArrayJson / encodeValueMapJson → encodeValueJson      [Classes/AppsFlyer/AppsFlyerRpc.cpp]
Inbound:
  detail::toAppsFlyerResult → extractJsonRawFieldImpl(response, "data")
  detail::extractJsonObjectField / extractJsonRawField
  detail::decodeJsonObjectToValueMap → parseJsonValue / parseJsonObjectContents / valueFromJsonNumberToken
```

---

## Files
| File | Role |
|------|------|
| `Classes/AppsFlyer/AppsFlyerRpc.h` | `appsflyer::detail` JSON helper declarations |
| `Classes/AppsFlyer/AppsFlyerRpc.cpp` | Encoder and recursive-descent decoder |

---

## Input / Output
| | |
|--|--|
| **Input** | `cocos2d::ValueMap` / strings / numbers (outbound); JSON text (inbound). |
| **Output** | JSON object text (outbound); `cocos2d::ValueMap` (inbound). |

---

## Tests
`test_json_number_encoding_ignores_global_locale`, `test_decode_json_object_numbers_and_nesting`, `test_extract_json_raw_field`, `test_rpc_envelope_data_unwrap` in `tests/af-task/AppsFlyerTaskTests.cpp`.

---

## Known Limitations
- `unescapeJsonString` decodes only `\\"`, `\\\\`, `\\/`, `\\n`, `\\t`; `\\uXXXX`, `\\r`, `\\b`, `\\f` stay as literal text (both `org.json` and `JSONSerialization` emit `\\uXXXX` for control characters).
- `escapeJsonString` escapes only `\\`, `"`, `\\n`, `\\r`, `\\t`; other control characters produce invalid JSON.
- Integers outside the 32-bit range decode as `DOUBLE`; `encodeValueJson` writes `null` for `Value` types it does not list.
- `extractJsonObjectField` / `extractJsonStringField` find the first textual match of the key anywhere in the text, not the top-level key.

---

## Dependencies
```mermaid
flowchart LR
    F005["F-005 · JSON Encoding and ValueMap Decoding"]:::sdkCore
    classDef sdkCore fill:#4C6EF5,color:#fff
```

No `depends_on`: this is a foundation (or standalone) piece that other features build on; it calls no other catalogued feature.
