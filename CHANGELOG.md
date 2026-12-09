# Versions

## 7.1.0-rc1

## Unreleased

## 7.0.0
- **BREAKING:** Plugin **7.0.0** targets **AppsFlyer SDK 7** (RPC) on **Android** and **iOS**.
- Update to AppsFlyer native SDK **7.1.0** on Android (**`af-android-sdk` BOM** + **`af-android-plugin-bridge`**) and iOS (**AppsFlyerLib-Static** + **AppsFlyerRPC** via Swift Package Manager). Version pins live in [`version/`](version/).
- **BREAKING:** AppsFlyer native SDKs are **not** vendored in the plugin repo. Integrate via **Gradle/Maven** on Android and **SwiftPM** on iOS; copy the plugin **C++** tree into your game and wire platform bridges per [`docs/Migration-Guide.md`](docs/Migration-Guide.md), [`docs/Android-README.md`](docs/Android-README.md), and [`docs/iOS-README.md`](docs/iOS-README.md). **minSdk ≥ API 21** (Android); **iOS deployment target ≥ 15.0** (see `version/*.json`).
- **BREAKING:** `AppsFlyerX` matches the SDK 7 RPC API: methods return **`AppsFlyerTask`** with optional **`whenComplete`**. Removed **`initSdk()`**, legacy void listener setters, and the old initialization batching model. Use **`InitParams`**, **`registerDeepLinkListener` / `registerConversionListener` / `registerSessionReadyListener`**, then **`init`** and **`start`** in that order ([`docs/SDK7-Lifecycle.md`](docs/SDK7-Lifecycle.md)).
- **BREAKING:** Deep linking uses **`appsflyer::DeepLinkData`** instead of **`AppsFlyerXDeepLinkResult`**. Conversion and deep-link callbacks deliver structured maps (e.g. `deep_link_value`, `media_source`) where the native SDK provides them.
- **BREAKING:** Removed SDK 6 helper types (`AFSDKXPurchaseDetails`, `AFSDKXValidateAndLogResult`, `AFXAdRevenueData`, `AppsFlyerXConsent`, `EmailCryptTypeX`). Use generated **`*Params`** structs for purchases, ad revenue, and consent ([`docs/API.md`](docs/API.md)).
- **BREAKING:** **`validateAndLogInAppPurchase`** uses **`PurchaseType`** and **`InAppPurchaseDetails`**; **`logAdRevenue`** uses **`LogAdRevenueParams`** with **`MediationNetwork`**; Android log level is set via the API’s **`androidLogLevel`** field on **`setLogLevel`**.
- Updated **`AppsFlyerXMacro.h`** event/param constants for SDK 7.x; use **`logAdRevenue`** for ad-revenue fields instead of legacy event-parameter macros for mediation payloads.
- **Android:** Warm-start deep links require forwarding the new intent in **`onNewIntent`** (`setIntent`) in addition to the RPC **`onActivityCreated`** hook — see the sample **`AppActivity`** and Android README.
- **iOS:** Forward launch options, **`openURL`**, and universal links from **`AppController`**; the plugin buffers early deep-link URLs until C++ **`init`** completes — see the sample **`AppController`** and iOS README.
- CMake sample: run **`./scripts/setup-ios-spm.sh`** after each **`cmake -B`** before building with Xcode or **`build-ios-cmake.sh`**; Apple Silicon simulator builds may require **x86_64** for the bundled cocos2d prebuilts ([iOS README — Case A](docs/iOS-README.md#case-a--cmake-sample)).

## 6.18.0
    - update Android SDK to 6.18.0
    - update iOS SDK to 6.18.0

## 6.10.3
    - update Android SDK to 6.10.3
    - update iOS SDK to 6.10.1

## 6.9.4
    - update Android SDK to 6.9.4
    - update iOS SDK to 6.9.1

## 6.8.2
    - update Android SDK to 6.8.2

## 6.8.0
    - update iOS SDK to 6.8.1
    - update Android SDK to 6.8.0
    - new android API setDisableNetworkData 

## 6.5.2
    - update iOS SDK to 6.5.2
    - update Android SDK to 6.5.2

## 6.4.4
    - update iOS SDK to 6.4.4
    - update Android SDK to 6.4.3
    - new API generateUserInvite
    - new API logInvite

## 6.4.0
    - update iOS SDK to 6.4.0
    - update Android SDK to 6.4.0
    - new API setSharingFilterForPartners
    - Deprecated API setSharingFilterForAllPartners and setSharingFilter

## 6.3.5
    - update iOS SDK to 6.3.5
    - new API for iOS setCurrentDeviceLanguage

## 6.3.2
    - iOS SDK 6.3.2
    - Android SDK 6.3.2
    -disableAdvertiserIdentifier support for Android added

## 6.3.0
    - iOS SDK 6.3.0
    - Android SDK 6.3.0
    -new API setOneLinkCustomDomain

## 6.2.6
    - iOS SDK 6.2.6
    - Android SDK 6.2.3

## 6.2.41
    - fix

## 6.2.4
    - iOS SDK 6.2.4
    - fixes

## 6.2.3
    - iOS SDK 6.2.3 

## 6.2.1
    -fix 

## 6.2.0
    - iOS SDK 6.2.0
    - Android SDK 6.2.0
    - new API setPartnerData

## 6.1.4
    - iOS SDK 6.1.3
    - Android SDK 6.1.4
    - new API for unified deep linking
   
----------

## 6.0.3
    - iOS SDK 6.0.3
    - APIs renamed:
    |Before v6   | v6  |
|---|---|
| trackAppLaunch | start|
| trackEvent  | logEvent  |
| trackLocation | logLocation|
| stopTracking  | stop  |
| validateAndTrackInAppPurchase  | validateAndLogInAppPurchase  |
| setDeviceTrackingDisabled | anonymizeUser|

----------

## 5.4.1

Release date: Aug 5, 2020
Release type: Major / **Minor** / Hotfix

Android SDK is updated to v5.4.1
iOS SDK is updated to v5.4.1

 **Technical Story**

Cocos2dx >> Support for "sharingFilter"
Cocos2dx >> Support for "sharingFilterForAllPartners"

----------

## 1.1.0

Release date: Jul 15, 2019
Release type: Major / **Minor** / Hotfix

Android SDK is updated to v4.10.1
iOS SDK is updated to v4.10.2

 **Technical Story**

Cocos2dx >> Support for "stopTracking"

----------


## 1.0.2

Release date: Apr 4, 2019
Release type: Major / Minor / **Hotfix**

 **Technical Story**
- Cocos: gradle + install referrer
- Cocos2dx plugin >> Docs update

**Bugs**
 - Cocos2dx >> SDK is not able to send events to AF without using `setOnConversionDataReceived`


----------
