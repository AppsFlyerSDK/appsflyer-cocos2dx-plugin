# AppsFlyer Cocos2d-x Plugin — Feature Catalog Index

59 catalogued features across 6 categories, covering all 81 public `AppsFlyerX` methods. F-059 is a `removed` tombstone for the SDK 6 API that 7.x dropped. See `DIAGRAM.md` for the dependency and initialization diagrams and the full dependency table, and `TEMPLATE.md` for the entry format.

> **Verification status:** Every entry was built on **2026-12-14** from `master` (plugin 7.1.0, RPC schema 1.3.1, af-android-sdk-bom / af-android-plugin-bridge 7.1.0, AppsFlyerRPC / AppsFlyerFramework-Static 7.1.0). Sources read: the generated facade and encoders (`Classes/AppsFlyer/generated/`), the hand-written transport (`AppsFlyerRpc.cpp`, `AppsFlyerRpcWorker.cpp`, `AppsFlyerTask.cpp`), the Kotlin and Swift / Obj-C++ bridges, the schema, the sample app, the tests and the CI / release workflows. Wire methods and keys in every call chain were extracted from the generated C++, not from the schema alone. The native RPC layers (`AppsFlyerRpcHandler` in af-android-plugin-bridge, `AppsFlyerRPCBridge` in AppsFlyerRPC) are binary dependencies, so call chains stop there. `last_verified` records a source audit; device behaviour is covered only where the E2E plan says so. Business Purpose sections were not enriched from Notion or Jira.

---

## sdkCore

SDK lifecycle, the generated `AppsFlyerX` facade, the JSON-RPC transport, task completion, native bridges and low-level SDK configuration.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-001](F-001-sdk-initialization.md) | SDK Initialization (init) | active | both |
| [F-002](F-002-sdk-start.md) | SDK Start | active | both |
| [F-003](F-003-rpc-transport.md) | Async JSON-RPC Transport (executeRpc) | active | both |
| [F-004](F-004-appsflyer-task-completion.md) | AppsFlyerTask Completion and Game-Thread Delivery | active | both |
| [F-005](F-005-json-codec.md) | JSON Encoding and ValueMap Decoding | active | both |
| [F-006](F-006-android-kotlin-rpc-bridge.md) | Android Kotlin RPC Bridge | active | android |
| [F-007](F-007-ios-swift-rpc-bridge.md) | iOS Swift / Obj-C++ RPC Bridge | active | ios |
| [F-008](F-008-rpc-event-demux.md) | RPC Event Demux and Listener Registry | active | both |
| [F-009](F-009-plugin-metadata.md) | Plugin Metadata Reporting (setPluginInfo) | active | both |
| [F-010](F-010-stop-sdk.md) | Stop / Resume SDK | active | both |
| [F-011](F-011-debug-and-log-level.md) | Debug Logging and Log Level | active | both |
| [F-012](F-012-custom-host.md) | Custom Host | active | both |
| [F-013](F-013-min-time-between-sessions.md) | Minimum Time Between Sessions | active | both |
| [F-014](F-014-sdk-version.md) | SDK Version | active | both |
| [F-015](F-015-android-session-lifecycle.md) | Android Session Lifecycle (onPause, logSession) | active | android |
| [F-059](F-059-sdk6-api-removed.md) | SDK 6 API Surface (removed in 7.x) | removed | both |

## privacyAndIdentity

User and device identity, consent, privacy opt-outs and partner data sharing.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-016](F-016-customer-user-id.md) | Customer User ID | active | both |
| [F-017](F-017-appsflyer-and-attribution-ids.md) | AppsFlyer UID and Attribution ID | active | both |
| [F-018](F-018-consent-data.md) | Consent Data (DMA / GDPR) | active | both |
| [F-019](F-019-tcf-data-collection.md) | TCF Data Collection | active | both |
| [F-020](F-020-anonymize-user.md) | Anonymize User | active | both |
| [F-021](F-021-user-pii.md) | User PII (email, phone, names, Facebook login) | active | both |
| [F-022](F-022-advertising-id-opt-out.md) | Advertising ID Opt-Out | active | both |
| [F-023](F-023-android-device-identifiers.md) | Android Device Identifiers | active | android |
| [F-024](F-024-android-network-data-opt-out.md) | Android Network Data Opt-Out | active | android |
| [F-025](F-025-ios-device-signals.md) | iOS Device Signals (IDFV, device name, language) | active | ios |
| [F-026](F-026-apple-ads-and-skan-opt-out.md) | Apple Ads and SKAdNetwork Opt-Out | active | ios |
| [F-027](F-027-partner-sharing-filter.md) | Partner Sharing Filter | active | both |
| [F-028](F-028-partner-data.md) | Partner Data | active | both |
| [F-029](F-029-install-id.md) | Install ID | active | both |

## measurement

In-app events, revenue, ad revenue, location, uninstall, push, cross-promotion and install configuration.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-030](F-030-in-app-events.md) | In-App Events | active | both |
| [F-031](F-031-currency-code.md) | Currency Code | active | both |
| [F-032](F-032-additional-data.md) | Additional Data | active | both |
| [F-033](F-033-ad-revenue.md) | Ad Revenue | active | both |
| [F-034](F-034-location.md) | Location | active | both |
| [F-035](F-035-uninstall-measurement.md) | Uninstall Measurement | active | both |
| [F-036](F-036-push-notification-measurement.md) | Push Notification Measurement | active | both |
| [F-037](F-037-cross-promotion.md) | Cross-Promotion | active | both |
| [F-038](F-038-out-of-store-and-preinstall.md) | Out-of-Store and Preinstall Attribution | active | android |
| [F-039](F-039-android-install-config.md) | Android Install Configuration | active | android |
| [F-040](F-040-event-name-constants.md) | In-App Event Name Constants | active | both |

## purchaseValidation

Store purchase validation.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-041](F-041-in-app-purchase-validation.md) | In-App Purchase Validation | active | both |
| [F-042](F-042-ios-receipt-validation-sandbox.md) | iOS Receipt Validation Sandbox | active | ios |

## deepLinking

Attribution listeners, unified deep linking, native link forwarding, OneLink and user invites.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-043](F-043-conversion-listener.md) | Conversion Data Listener | active | both |
| [F-044](F-044-unified-deep-link-listener.md) | Unified Deep Link Listener | active | both |
| [F-045](F-045-session-ready-listener.md) | Session Ready Listener | active | both |
| [F-046](F-046-manual-deep-link-resolution.md) | Manual and Deferred Deep Link Resolution | active | both |
| [F-047](F-047-android-deep-link-intent-forwarding.md) | Android Deep Link Intent Forwarding | active | android |
| [F-048](F-048-ios-uikit-deep-link-buffer.md) | iOS UIKit Deep Link Forwarding and Buffer | active | ios |
| [F-049](F-049-onelink-url-config.md) | OneLink URL Configuration | active | both |
| [F-050](F-050-user-invite-links.md) | User Invite Links | active | both |
| [F-051](F-051-facebook-deferred-applinks.md) | Facebook Deferred App Links | active | both |

## buildAndPackaging

Schema codegen, integration and build per platform, version pins, CI, release pipeline and the QA sample.

| ID | Name | Status | Platform |
|----|------|--------|----------|
| [F-052](F-052-rpc-schema-codegen.md) | RPC Schema and C++ Codegen | active | both |
| [F-053](F-053-android-integration-build.md) | Android Integration and Build | active | android |
| [F-054](F-054-ios-integration-build.md) | iOS Integration and Build | active | ios |
| [F-055](F-055-version-pins.md) | Version Pins and Consistency Check | active | both |
| [F-056](F-056-ci-lint-test-build.md) | CI: Lint, Test & Build | active | both |
| [F-057](F-057-rc-release-pipeline.md) | RC and Production Release Pipeline | active | both |
| [F-058](F-058-qa-sample-app.md) | QA Sample App and E2E Plans | active | both |

## Public method → feature lookup

Every public static method of `AppsFlyerX` (`Classes/AppsFlyer/AppsFlyerX.h` → `generated/AppsFlyerXSchemaMethods.generated.h`, 81 methods) maps to exactly one feature. The Android / iOS columns give the wire method sent through `executeRpc`. `— (501)` means the generated code returns `unsupportedPlatformTask` (error 501) on that platform; `— (C++ only)` means the call clears the C++ handler and succeeds without a native call. Every method returns `AppsFlyerTask` and takes an optional `AppsFlyerCompletion`.

| Method | Feature | Android wire | iOS wire | Result (`dataJson`) |
|--------|---------|--------------|----------|---------------------|
| `addPushNotificationDeepLinkPath` | [F-036](F-036-push-notification-measurement.md) | `addPushNotificationDeepLinkPath` | `addPushNotificationDeepLinkPath` | null |
| `anonymizeUser` | [F-020](F-020-anonymize-user.md) | `anonymizeUser` | `anonymizeUser` | null |
| `appendParametersToDeepLinkingURL` | [F-049](F-049-onelink-url-config.md) | `appendParametersToDeepLinkingURL` | `appendParametersToDeepLinkingURL` | null |
| `clearUserPii` | [F-021](F-021-user-pii.md) | `clearUserPii` | `clearUserPii` | null |
| `collectDataFromLauncherActivity` | [F-039](F-039-android-install-config.md) | `collectDataFromLauncherActivity` | — (501) | null |
| `disableAppSetId` | [F-023](F-023-android-device-identifiers.md) | `disableAppSetId` | — (501) | null |
| `disableAutomaticDeferredDeepLink` | [F-046](F-046-manual-deep-link-resolution.md) | `disableAutomaticDeferredDeepLink` | `disableAutomaticDeferredDeepLink` | null |
| `enableDebug` | [F-011](F-011-debug-and-log-level.md) | `isDebug` | `isDebug` | null |
| `enableFacebookDeferredApplinks` | [F-051](F-051-facebook-deferred-applinks.md) | `enableFacebookDeferredApplinks` | `enableFacebookDeferredApplinks` | null |
| `enableTCFDataCollection` | [F-019](F-019-tcf-data-collection.md) | `enableTCFDataCollection` | `enableTCFDataCollection` | null |
| `fetchAppsFlyerUID` (→ `appsflyer::getAppsFlyerUID`) | [F-017](F-017-appsflyer-and-attribution-ids.md) | `getAppsFlyerUID` | `getAppsFlyerUID` | string or null |
| `generateInviteLink` | [F-050](F-050-user-invite-links.md) | `generateInviteLink` | `generateInviteLink` | string |
| `getAttributionId` | [F-017](F-017-appsflyer-and-attribution-ids.md) | `getAttributionId` | — (501) | string or null |
| `getHostName` | [F-012](F-012-custom-host.md) | `getHostName` | `getHostName` | string |
| `getHostPrefix` | [F-012](F-012-custom-host.md) | `getHostPrefix` | `getHostPrefix` | string |
| `getOutOfStore` | [F-038](F-038-out-of-store-and-preinstall.md) | `getOutOfStore` | — (501) | string or null |
| `getSdkVersion` | [F-014](F-014-sdk-version.md) | `getSdkVersion` | `getSdkVersion` | string |
| `handlePushNotification` | [F-036](F-036-push-notification-measurement.md) | — (501) | `handlePushNotification` | null |
| `init` | [F-001](F-001-sdk-initialization.md) | `init` | `initialize` | null |
| `isPreInstalledApp` | [F-038](F-038-out-of-store-and-preinstall.md) | `isPreInstalledApp` | — (501) | boolean |
| `isSessionReady` | [F-045](F-045-session-ready-listener.md) | `isSessionReady` | `isSessionReady` | boolean |
| `isStopped` | [F-010](F-010-stop-sdk.md) | `isStopped` | `isStopped` | boolean |
| `logAdRevenue` | [F-033](F-033-ad-revenue.md) | `logAdRevenue` | `logAdRevenue` | null |
| `logAndOpenStore` | [F-037](F-037-cross-promotion.md) | `logAndOpenStore` | `logAndOpenStore` | null |
| `logCrossPromoteImpression` | [F-037](F-037-cross-promotion.md) | `logCrossPromoteImpression` | `logCrossPromoteImpression` | null |
| `logEvent` | [F-030](F-030-in-app-events.md) | `logEvent` | `logEvent` | null |
| `logInvite` | [F-050](F-050-user-invite-links.md) | `logInvite` | `logInvite` | null |
| `logLocation` | [F-034](F-034-location.md) | `logLocation` | `logLocation` | null |
| `logSession` | [F-015](F-015-android-session-lifecycle.md) | `logSession` | — (501) | null |
| `onPause` | [F-015](F-015-android-session-lifecycle.md) | `onPause` | — (501) | null |
| `performDeepLinking` | [F-046](F-046-manual-deep-link-resolution.md) | `performDeepLinking` | `performDeepLinking` | null |
| `performDeferredDeepLinking` | [F-046](F-046-manual-deep-link-resolution.md) | `performDeferredDeepLinking` | `performDeferredDeepLinking` | null |
| `registerConversionListener` | [F-043](F-043-conversion-listener.md) | `registerConversionListener` | `registerConversionListener` | registration |
| `registerDeepLinkListener` | [F-044](F-044-unified-deep-link-listener.md) | `subscribeForDeepLink` | `registerDeeplinkListener` | registration |
| `registerSessionReadyListener` | [F-045](F-045-session-ready-listener.md) | `registerSessionReadyListener` | `registerSessionReadyListener` | registration |
| `sendPushNotificationData` | [F-036](F-036-push-notification-measurement.md) | `sendPushNotificationData` | — (501) | null |
| `setAdditionalData` | [F-032](F-032-additional-data.md) | `setAdditionalData` | `setAdditionalData` | null |
| `setAndroidIdData` | [F-023](F-023-android-device-identifiers.md) | `setAndroidIdData` | — (501) | null |
| `setAppId` | [F-039](F-039-android-install-config.md) | `setAppId` | — (501) | null |
| `setAppInviteOneLink` | [F-050](F-050-user-invite-links.md) | `setAppInviteOneLink` | `setAppInviteOneLink` | null |
| `setCollectAndroidID` | [F-023](F-023-android-device-identifiers.md) | `setCollectAndroidID` | — (501) | null |
| `setConsentData` | [F-018](F-018-consent-data.md) | `setConsentData` | `setConsentData` | null |
| `setCurrencyCode` | [F-031](F-031-currency-code.md) | `setCurrencyCode` | `setCurrencyCode` | null |
| `setCurrentDeviceLanguage` | [F-025](F-025-ios-device-signals.md) | — (501) | `setCurrentDeviceLanguage` | null |
| `setCustomerUserId` | [F-016](F-016-customer-user-id.md) | `setCustomerUserId` | `setCustomerUserId` | null |
| `setDeepLinkTimeout` | [F-046](F-046-manual-deep-link-resolution.md) | `setDeepLinkTimeout` | `setDeepLinkTimeout` | null |
| `setDisableAdvertisingIdentifiers` | [F-022](F-022-advertising-id-opt-out.md) | `setDisableAdvertisingIdentifiers` | `setDisableAdvertisingIdentifiers` | null |
| `setDisableAppleAdsAttribution` | [F-026](F-026-apple-ads-and-skan-opt-out.md) | — (501) | `setDisableAppleAdsAttribution` | null |
| `setDisableCollectASA` | [F-026](F-026-apple-ads-and-skan-opt-out.md) | — (501) | `setDisableCollectASA` | null |
| `setDisableIDFVCollection` | [F-025](F-025-ios-device-signals.md) | — (501) | `setDisableIDFVCollection` | null |
| `setDisableNetworkData` | [F-024](F-024-android-network-data-opt-out.md) | `setDisableNetworkData` | — (501) | null |
| `setDisableSKAdNetwork` | [F-026](F-026-apple-ads-and-skan-opt-out.md) | — (501) | `setDisableSKAdNetwork` | null |
| `setFacebookDeferredAppLink` | [F-051](F-051-facebook-deferred-applinks.md) | — (501) | `setFacebookDeferredAppLink` | null |
| `setHost` | [F-012](F-012-custom-host.md) | `setHost` | `setHost` | null |
| `setImeiData` | [F-023](F-023-android-device-identifiers.md) | `setImeiData` | — (501) | null |
| `setInstallId` | [F-029](F-029-install-id.md) | `setInstallId` | `setInstallId` | null |
| `setIsUpdate` | [F-039](F-039-android-install-config.md) | `setIsUpdate` | — (501) | null |
| `setLogLevel` | [F-011](F-011-debug-and-log-level.md) | `setLogLevel` | — (501) | null |
| `setMinTimeBetweenSessions` | [F-013](F-013-min-time-between-sessions.md) | `setMinTimeBetweenSessions` | `setMinTimeBetweenSessions` | null |
| `setOaidData` | [F-023](F-023-android-device-identifiers.md) | `setOaidData` | — (501) | null |
| `setOneLinkCustomDomain` | [F-049](F-049-onelink-url-config.md) | `setOneLinkCustomDomain` | `setOneLinkCustomDomain` | null |
| `setOutOfStore` | [F-038](F-038-out-of-store-and-preinstall.md) | `setOutOfStore` | — (501) | null |
| `setPartnerData` | [F-028](F-028-partner-data.md) | `setPartnerData` | `setPartnerData` | null |
| `setPreinstallAttribution` | [F-038](F-038-out-of-store-and-preinstall.md) | `setPreinstallAttribution` | — (501) | null |
| `setResolveDeepLinkURLs` | [F-049](F-049-onelink-url-config.md) | `setResolveDeepLinkURLs` | `setResolveDeepLinkURLs` | null |
| `setSharingFilterForPartners` | [F-027](F-027-partner-sharing-filter.md) | `setSharingFilterForPartners` | `setSharingFilterForPartners` | null |
| `setShouldCollectDeviceName` | [F-025](F-025-ios-device-signals.md) | — (501) | `setShouldCollectDeviceName` | null |
| `setUseReceiptValidationSandbox` | [F-042](F-042-ios-receipt-validation-sandbox.md) | — (501) | `setUseReceiptValidationSandbox` | null |
| `setUserEmail` | [F-021](F-021-user-pii.md) | `setUserEmail` | `setUserEmail` | null |
| `setUserFbLoginId` | [F-021](F-021-user-pii.md) | `setUserFbLoginId` | `setUserFbLoginId` | null |
| `setUserFirstName` | [F-021](F-021-user-pii.md) | `setUserFirstName` | `setUserFirstName` | null |
| `setUserLastName` | [F-021](F-021-user-pii.md) | `setUserLastName` | `setUserLastName` | null |
| `setUserPhone` | [F-021](F-021-user-pii.md) | `setUserPhone` | `setUserPhone` | null |
| `setUseUninstallSandbox` | [F-035](F-035-uninstall-measurement.md) | — (501) | `setUseUninstallSandbox` | null |
| `start` | [F-002](F-002-sdk-start.md) | `start` | `start` | null |
| `stop` | [F-010](F-010-stop-sdk.md) | `stop` | `stop` | null |
| `unregisterConversionListener` | [F-043](F-043-conversion-listener.md) | `unregisterConversionListener` | — (C++ only) | null |
| `unregisterDeepLinkListener` | [F-044](F-044-unified-deep-link-listener.md) | `unsubscribeForDeepLink` | — (C++ only) | null |
| `unregisterSessionReadyListener` | [F-045](F-045-session-ready-listener.md) | `unregisterSessionReadyListener` | `unregisterSessionReadyListener` | null |
| `updateServerUninstallToken` | [F-035](F-035-uninstall-measurement.md) | `updateServerUninstallToken` | `registerUninstall` | null |
| `validateAndLogInAppPurchase` | [F-041](F-041-in-app-purchase-validation.md) | `validateAndLogInAppPurchase` | `validateAndLogInAppPurchase` | object |

Schema methods that are not public in Cocos (`plugins.cocos2dx` not `public`): `setPluginInfo` (sent automatically, F-009), `handleLaunchOptions`, `handleOpenUrl`, `handleOpenURL`, `continueUserActivity` (iOS UIKit forwarding is done natively, F-048).
