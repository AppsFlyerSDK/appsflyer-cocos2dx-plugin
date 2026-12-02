# Sample QA app, E2E, and smoke

The repository includes an auto-run QA shell in the Cocos sample (`Classes/AfQa/`) that emits **`[AF_QA]`** lines for `scripts/af-scenario-runner.sh`. Plans live under [`.af-e2e/`](../.af-e2e/) (pre-publish E2E) and [`.af-smoke/`](../.af-smoke/) (post-RC smoke).

## Credentials (`DEV_KEY` / `APP_ID`)

| Where | Purpose |
| --- | --- |
| Repo root `.env` | Local authoring (gitignored) |
| `Resources/af-qa.env` | **Bundled** in APK/IPA — read at runtime via `AfQaConfig` |
| GitHub secret `ENV_FILE` | CI; see [`github-actions-ENV_FILE.md`](github-actions-ENV_FILE.md) |

Android **does not package** asset files whose names start with `.`, so the sample uses **`af-qa.env`** (not `Resources/.env` inside the APK). iOS CMake resource globs also skip dotfiles.

Before building the sample:

```bash
cp .af-e2e/env.example .env   # edit DEV_KEY= and APP_ID=
./scripts/cocos-prepare-qa-env.sh
```

Verify the APK (optional):

```bash
unzip -l proj.android-studio/app/build/outputs/apk/debug/AppsFlyerCocos2dX-debug.apk | grep af-qa.env
```

## `[AF_QA]` logging

`AfQaLog` writes every contract line to:

- **On-screen** — “QA log (on-device)” panel in `HelloWorldScene`
- **Logcat / Xcode console** — Android tag `AF_QA`; `stdout` on Apple platforms
- **`af_qa_logs.txt`** — app writable path (used by `af-scenario-runner.sh` on Android via `run-as`)

The auto-run ends with **`[AF_QA][AUTO_APIS] --- Auto run complete ---`**, which phase 1 uses as a readiness marker before log capture.

## Local Android E2E

Prerequisites: `jq`, `adb`, booted emulator, repo `.env` prepared as above, Cocos engine (`./scripts/cocos-fetch-engine.sh` if `cocos2d/` is missing).

```bash
chmod +x scripts/*.sh
./scripts/cocos-prepare-qa-env.sh
./scripts/cocos-build-e2e.sh android
./scripts/af-scenario-runner.sh --platform android --plan .af-e2e/test-plan.json --verbose
```

### Emulator ABI vs Gradle

cocos2d-x 4.0 prebuilt natives ship for **`arm64-v8a`**, **`armeabi-v7a`**, and **`x86`** only — **not `x86_64`**.

`cocos-build-e2e.sh` picks an ABI automatically (`arm64-v8a` on Apple Silicon, `x86` on Linux CI). **Match the emulator** to the ABI you build:

| Host / CI | Typical build | Emulator |
| --- | --- | --- |
| macOS arm64 | `arm64-v8a` | arm64-v8a system image |
| Linux CI | `x86` | `x86` AVD (GitHub workflows) |

Override: `PROP_APP_ABI=arm64-v8a ./scripts/cocos-build-e2e.sh android`

## Local iOS E2E

```bash
./scripts/cocos-prepare-qa-env.sh
./scripts/cocos-build-e2e.sh ios
xcrun simctl boot <UDID>   # if needed
./scripts/af-scenario-runner.sh --platform ios --plan .af-e2e/test-plan.json --verbose
```

Case A build notes (link paths, simulator **x86_64** on Apple Silicon): see [iOS-README.md — Case A](iOS-README.md#case-a--cmake-sample). This repo’s E2E entry point is `./scripts/cocos-build-e2e.sh ios` (same CMake + SPM flow as the sample).

### iOS-only E2E behavior (sample app)

| Topic | Behavior |
| --- | --- |
| **Push permission alert** | CMake defines **`AF_QA_SAMPLE`** on the iOS sample target — push registration in `AppController` is **skipped** so unattended runs are not blocked on the notification dialog. |
| **`simctl launch -deepLinkURL`** | Parsed at launch; after **5s** `AppController` replays via `application:openURL:options:` (same pattern as the Flutter example E2E app). |
| **HTTP 200 checks** | Android uses native SDK log lines (`response code:200`). iOS counts the three auto event **`[AF_QA][logEvent…] result: SUCCESS`** lines (explicit patterns — avoid `[^\]]` in regex; macOS `grep -E` mishandles it). Checks use `"platforms": ["ios"]` / `["android"]`. |

## Deep links (E2E phases 2–3)

Plan URL scheme: **`afqa-cocos://deeplink`** on bundle **`com.appsflyer.cocos2dX`** (see [`.af-e2e/test-plan.json`](../.af-e2e/test-plan.json)).

Sample integration requirements:

1. **`android:launchMode="singleTask"`** on the launcher activity — avoids a second activity instance on VIEW intents (which drops RPC events on the Cocos game thread).
2. **`onNewIntent`** — `setIntent(intent)` plus **`AppsFlyerCocosRpcBridge.forwardViewIntentIfPresent(intent)`** so warm-start VIEW links run `performDeepLinking`.
3. **`registerDeepLinkListener`** before `init` (see [`SDK7-Lifecycle.md`](SDK7-Lifecycle.md)).

Success lines must include **`[AF_QA][CALLBACK][onDeepLinking] received: status=FOUND, deep_link_value=…`** (not only native SDK JSON in logcat).

After the deep link trigger, `af-scenario-runner.sh` **polls** `af_qa_logs.txt` every **`wait_after_trigger_poll_sec`** (default **5s**) for the first deeplink `log_contains` pattern (or optional `wait_after_trigger_marker`), up to **`wait_after_trigger_sec`** (cocos phases 2–3: **60s** max). It does not sleep the full ceiling when the callback appears early.

## Scripts and reports

| Script | Role |
| --- | --- |
| `cocos-prepare-qa-env.sh` | `.env` → `Resources/af-qa.env` |
| `cocos-build-e2e.sh` | Build sample APK/app for E2E |
| `af-scenario-runner.sh` | Run `.af-e2e` or `.af-smoke` plan |
| `ci-android-e2e-scenario.sh` | GitHub Android E2E entry |

JSON reports: `.af-e2e/reports/`.

## Smoke (post-RC)

See [`examples/qa-smoke-cocos/README.md`](../examples/qa-smoke-cocos/README.md).