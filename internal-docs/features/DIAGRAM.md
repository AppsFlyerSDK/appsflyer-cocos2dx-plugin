# AppsFlyer Cocos2d-x Plugin — Feature Diagrams

> **Verification status:** Dependency metadata was checked on **2026-12-14** against `master` (plugin 7.1.0, RPC schema 1.3.1): generated facade and encoders, the C++ transport, the Kotlin and Swift bridges, the sample app and the CI / release workflows. The removed tombstone (F-059) is absent from the diagrams.

## Section 1 — Runtime Flow (declared dependencies)

`A --> B` means **feature A declares B in `depends_on`**. These are implementation or workflow prerequisites, not related topics.

To keep the graph readable, edges to **F-003 (Async JSON-RPC Transport)** (43 features) and **F-004 (AppsFlyerTask Completion)** (42 features) are omitted; all of them are listed in Section 3. Features whose only dependencies are F-003 / F-004 therefore do not appear below.

```mermaid
flowchart TD
    subgraph sdkCore ["sdkCore"]
        F001["F-001<br/>SDK Initialization (init)"]:::sdkCore
        F002["F-002<br/>SDK Start"]:::sdkCore
        F003["F-003<br/>Async JSON-RPC Transport (executeRpc)"]:::sdkCore
        F005["F-005<br/>JSON Encoding and ValueMap Decoding"]:::sdkCore
        F006["F-006<br/>Android Kotlin RPC Bridge"]:::sdkCore
        F007["F-007<br/>iOS Swift / Obj-C++ RPC Bridge"]:::sdkCore
        F008["F-008<br/>RPC Event Demux and Listener Registry"]:::sdkCore
        F009["F-009<br/>Plugin Metadata Reporting (setPluginInfo)"]:::sdkCore
        F015["F-015<br/>Android Session Lifecycle (onPause, logSession)"]:::sdkCore
    end
    subgraph privacyAndIdentity ["privacyAndIdentity"]
        F017["F-017<br/>AppsFlyer UID and Attribution ID"]:::privacyAndIdentity
    end
    subgraph measurement ["measurement"]
        F030["F-030<br/>In-App Events"]:::measurement
        F033["F-033<br/>Ad Revenue"]:::measurement
        F040["F-040<br/>In-App Event Name Constants"]:::measurement
    end
    subgraph purchaseValidation ["purchaseValidation"]
        F041["F-041<br/>In-App Purchase Validation"]:::purchaseValidation
        F042["F-042<br/>iOS Receipt Validation Sandbox"]:::purchaseValidation
    end
    subgraph deepLinking ["deepLinking"]
        F043["F-043<br/>Conversion Data Listener"]:::deepLinking
        F044["F-044<br/>Unified Deep Link Listener"]:::deepLinking
        F045["F-045<br/>Session Ready Listener"]:::deepLinking
        F046["F-046<br/>Manual and Deferred Deep Link Resolution"]:::deepLinking
        F047["F-047<br/>Android Deep Link Intent Forwarding"]:::deepLinking
        F048["F-048<br/>iOS UIKit Deep Link Forwarding and Buffer"]:::deepLinking
    end
    subgraph buildAndPackaging ["buildAndPackaging"]
        F052["F-052<br/>RPC Schema and C++ Codegen"]:::buildAndPackaging
        F053["F-053<br/>Android Integration and Build"]:::buildAndPackaging
        F054["F-054<br/>iOS Integration and Build"]:::buildAndPackaging
        F055["F-055<br/>Version Pins and Consistency Check"]:::buildAndPackaging
        F056["F-056<br/>CI: Lint, Test & Build"]:::buildAndPackaging
        F057["F-057<br/>RC and Production Release Pipeline"]:::buildAndPackaging
        F058["F-058<br/>QA Sample App and E2E Plans"]:::buildAndPackaging
    end

    F001 --> F009
    F002 --> F001
    F003 --> F005
    F003 --> F006
    F003 --> F007
    F008 --> F005
    F008 --> F006
    F008 --> F007
    F015 --> F001
    F017 --> F001
    F030 --> F002
    F030 --> F040
    F033 --> F002
    F041 --> F002
    F042 --> F041
    F043 --> F008
    F044 --> F008
    F045 --> F008
    F046 --> F044
    F047 --> F006
    F047 --> F044
    F048 --> F001
    F048 --> F007
    F048 --> F044
    F053 --> F006
    F053 --> F052
    F054 --> F007
    F054 --> F052
    F055 --> F009
    F056 --> F052
    F056 --> F055
    F057 --> F055
    F057 --> F056
    F057 --> F058
    F058 --> F001
    F058 --> F002
    F058 --> F043
    F058 --> F044
    F058 --> F045

    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef privacyAndIdentity fill:#12B886,color:#fff
    classDef measurement fill:#E8590C,color:#fff
    classDef purchaseValidation fill:#F59F00,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
    classDef buildAndPackaging fill:#7048E8,color:#fff
```

## Section 2 — Initialization Flow

What runs at app start, in the order `docs/SDK7-Lifecycle.md` and the sample (`Classes/AfQa/AfQaAutoRun.cpp`) use. Every arrow after the native hooks is an RPC on the single C++ worker, so the order is preserved.

```mermaid
flowchart LR
    NAT["Native hooks<br/>Android: onActivityCreated + intent forward (F-006, F-047)<br/>iOS: installEventPipeline + handleLaunchOptions (F-007, F-048)"]:::sdkCore
    F044["F-044<br/>registerDeepLinkListener"]:::deepLinking
    CFG["enableDebug · setCustomerUserId<br/>setCurrencyCode · setAdditionalData"]:::sdkCore
    F009["F-009<br/>setPluginInfo (auto)"]:::sdkCore
    F001["F-001<br/>init"]:::sdkCore
    F043["F-043<br/>registerConversionListener"]:::deepLinking
    F045["F-045<br/>registerSessionReadyListener"]:::deepLinking
    F002["F-002<br/>start(awaitResponse)"]:::sdkCore
    NAT --> F044 --> CFG --> F009 --> F001
    F001 -->|"iOS: bridgeReady flushes buffered links"| F043
    F043 --> F045
    F045 -->|"onSessionReady callback"| F002
    F002 --> EV(("events, conversion data, UDL"))
    classDef sdkCore fill:#4C6EF5,color:#fff
    classDef deepLinking fill:#E64980,color:#fff
```

`docs/SDK7-Lifecycle.md` recommends registering every listener before `init`; the sample registers the conversion and session-ready listeners after `init` succeeds. Both work because native events are buffered (64 per bus) until the C++ sink is attached, but events that reach C++ before any `register*Listener` call are dropped (F-008).

## Section 3 — Dependency Table

| Feature | Depends On | Note |
|---------|------------|------|
| F-001 · SDK Initialization (init) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-001 · SDK Initialization (init) | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-001 · SDK Initialization (init) | F-009 · Plugin Metadata Reporting (setPluginInfo) | Sends plugin info first. |
| F-002 · SDK Start | F-001 · SDK Initialization (init) | Needs initialized SDK. |
| F-002 · SDK Start | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-002 · SDK Start | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-003 · Async JSON-RPC Transport (executeRpc) | F-005 · JSON Encoding and ValueMap Decoding | Encodes params / parses envelope. |
| F-003 · Async JSON-RPC Transport (executeRpc) | F-006 · Android Kotlin RPC Bridge | Android native endpoint. |
| F-003 · Async JSON-RPC Transport (executeRpc) | F-007 · iOS Swift / Obj-C++ RPC Bridge | IOS native endpoint. |
| F-008 · RPC Event Demux and Listener Registry | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-008 · RPC Event Demux and Listener Registry | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-008 · RPC Event Demux and Listener Registry | F-005 · JSON Encoding and ValueMap Decoding | Parses event data. |
| F-008 · RPC Event Demux and Listener Registry | F-006 · Android Kotlin RPC Bridge | Android event source. |
| F-008 · RPC Event Demux and Listener Registry | F-007 · iOS Swift / Obj-C++ RPC Bridge | IOS event source. |
| F-009 · Plugin Metadata Reporting (setPluginInfo) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-010 · Stop / Resume SDK | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-010 · Stop / Resume SDK | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-011 · Debug Logging and Log Level | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-011 · Debug Logging and Log Level | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-012 · Custom Host | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-012 · Custom Host | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-013 · Minimum Time Between Sessions | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-013 · Minimum Time Between Sessions | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-014 · SDK Version | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-014 · SDK Version | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-015 · Android Session Lifecycle (onPause, logSession) | F-001 · SDK Initialization (init) | Needs initialized SDK. |
| F-015 · Android Session Lifecycle (onPause, logSession) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-015 · Android Session Lifecycle (onPause, logSession) | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-016 · Customer User ID | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-016 · Customer User ID | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-017 · AppsFlyer UID and Attribution ID | F-001 · SDK Initialization (init) | Needs initialized SDK. |
| F-017 · AppsFlyer UID and Attribution ID | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-017 · AppsFlyer UID and Attribution ID | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-018 · Consent Data (DMA / GDPR) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-018 · Consent Data (DMA / GDPR) | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-019 · TCF Data Collection | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-019 · TCF Data Collection | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-020 · Anonymize User | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-020 · Anonymize User | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-021 · User PII (email, phone, names, Facebook login) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-021 · User PII (email, phone, names, Facebook login) | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-022 · Advertising ID Opt-Out | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-022 · Advertising ID Opt-Out | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-023 · Android Device Identifiers | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-023 · Android Device Identifiers | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-024 · Android Network Data Opt-Out | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-024 · Android Network Data Opt-Out | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-025 · iOS Device Signals (IDFV, device name, language) | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-025 · iOS Device Signals (IDFV, device name, language) | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-026 · Apple Ads and SKAdNetwork Opt-Out | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-026 · Apple Ads and SKAdNetwork Opt-Out | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-027 · Partner Sharing Filter | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-027 · Partner Sharing Filter | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-028 · Partner Data | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-028 · Partner Data | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-029 · Install ID | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-029 · Install ID | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-030 · In-App Events | F-002 · SDK Start | Events need a started session. |
| F-030 · In-App Events | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-030 · In-App Events | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-030 · In-App Events | F-040 · In-App Event Name Constants | Standard event names. |
| F-031 · Currency Code | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-031 · Currency Code | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-032 · Additional Data | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-032 · Additional Data | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-033 · Ad Revenue | F-002 · SDK Start | Needs a started session. |
| F-033 · Ad Revenue | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-033 · Ad Revenue | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-034 · Location | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-034 · Location | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-035 · Uninstall Measurement | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-035 · Uninstall Measurement | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-036 · Push Notification Measurement | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-036 · Push Notification Measurement | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-037 · Cross-Promotion | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-037 · Cross-Promotion | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-038 · Out-of-Store and Preinstall Attribution | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-038 · Out-of-Store and Preinstall Attribution | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-039 · Android Install Configuration | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-039 · Android Install Configuration | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-041 · In-App Purchase Validation | F-002 · SDK Start | Needs a started session. |
| F-041 · In-App Purchase Validation | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-041 · In-App Purchase Validation | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-042 · iOS Receipt Validation Sandbox | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-042 · iOS Receipt Validation Sandbox | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-042 · iOS Receipt Validation Sandbox | F-041 · In-App Purchase Validation | Configures validation. |
| F-043 · Conversion Data Listener | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-043 · Conversion Data Listener | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-043 · Conversion Data Listener | F-008 · RPC Event Demux and Listener Registry | Events demuxed here. |
| F-044 · Unified Deep Link Listener | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-044 · Unified Deep Link Listener | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-044 · Unified Deep Link Listener | F-008 · RPC Event Demux and Listener Registry | Events demuxed here. |
| F-045 · Session Ready Listener | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-045 · Session Ready Listener | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-045 · Session Ready Listener | F-008 · RPC Event Demux and Listener Registry | Events demuxed here. |
| F-046 · Manual and Deferred Deep Link Resolution | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-046 · Manual and Deferred Deep Link Resolution | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-046 · Manual and Deferred Deep Link Resolution | F-044 · Unified Deep Link Listener | Results arrive on the UDL listener. |
| F-047 · Android Deep Link Intent Forwarding | F-006 · Android Kotlin RPC Bridge | Forwards through the Kotlin bridge. |
| F-047 · Android Deep Link Intent Forwarding | F-044 · Unified Deep Link Listener | Results reach the UDL listener. |
| F-048 · iOS UIKit Deep Link Forwarding and Buffer | F-001 · SDK Initialization (init) | Flushed after initialize succeeds. |
| F-048 · iOS UIKit Deep Link Forwarding and Buffer | F-007 · iOS Swift / Obj-C++ RPC Bridge | BridgeReady set by the Swift bridge. |
| F-048 · iOS UIKit Deep Link Forwarding and Buffer | F-044 · Unified Deep Link Listener | Results reach the UDL listener. |
| F-049 · OneLink URL Configuration | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-049 · OneLink URL Configuration | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-050 · User Invite Links | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-050 · User Invite Links | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-051 · Facebook Deferred App Links | F-003 · Async JSON-RPC Transport (executeRpc) | Wire call goes through `executeRpc` on the single RPC worker. |
| F-051 · Facebook Deferred App Links | F-004 · AppsFlyerTask Completion and Game-Thread Delivery | Result is delivered as an `AppsFlyerTask` completion on the game thread. |
| F-053 · Android Integration and Build | F-006 · Android Kotlin RPC Bridge | Ships the Kotlin bridge. |
| F-053 · Android Integration and Build | F-052 · RPC Schema and C++ Codegen | Compiles generated sources. |
| F-054 · iOS Integration and Build | F-007 · iOS Swift / Obj-C++ RPC Bridge | Ships the Swift bridge. |
| F-054 · iOS Integration and Build | F-052 · RPC Schema and C++ Codegen | Compiles generated sources. |
| F-055 · Version Pins and Consistency Check | F-009 · Plugin Metadata Reporting (setPluginInfo) | Plugin version reported to native. |
| F-056 · CI: Lint, Test & Build | F-052 · RPC Schema and C++ Codegen | Codegen parity. |
| F-056 · CI: Lint, Test & Build | F-055 · Version Pins and Consistency Check | Version check. |
| F-057 · RC and Production Release Pipeline | F-055 · Version Pins and Consistency Check | Bumps pins. |
| F-057 · RC and Production Release Pipeline | F-056 · CI: Lint, Test & Build | RC-CI. |
| F-057 · RC and Production Release Pipeline | F-058 · QA Sample App and E2E Plans | RC-E2E / smoke on the sample. |
| F-058 · QA Sample App and E2E Plans | F-001 · SDK Initialization (init) | Runs init. |
| F-058 · QA Sample App and E2E Plans | F-002 · SDK Start | Runs start. |
| F-058 · QA Sample App and E2E Plans | F-043 · Conversion Data Listener | Registers conversion listener. |
| F-058 · QA Sample App and E2E Plans | F-044 · Unified Deep Link Listener | Registers UDL listener. |
| F-058 · QA Sample App and E2E Plans | F-045 · Session Ready Listener | Starts in session-ready. |
