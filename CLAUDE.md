# CLAUDE.md

Guidance for Claude Code when working in the AppsFlyer Cocos2d-x plugin.

## Repository overview

Plugin 7.x is built on the AppsFlyer SDK 7 **JSON-RPC bridge**. The public C++ API is generated from the shared plugin RPC schema; each call is encoded as JSON, run on one background worker, passed to a thin native bridge (Kotlin on Android, Swift / Obj-C++ on iOS) and completed as an `AppsFlyerTask` on the cocos2d-x thread. The plugin is distributed as **source to copy**: integrators copy `Classes/AppsFlyer/` and the platform bridge files into their game and add the native dependencies (Gradle BOM on Android, SwiftPM on iOS). Only Android and iOS are supported.

| Path | What it is |
|------|------------|
| `Classes/AppsFlyer/AppsFlyerX.h` | Public entry; includes the generated facade |
| `Classes/AppsFlyer/generated/` | **Generated, do not edit by hand**: `AppsFlyerXSchemaMethods.generated.h` (81 static `AppsFlyerX` methods), `AppsFlyerRpcSchema.generated.{h,cpp}` (param structs, enums, per-platform wire encoders), `AppsFlyerPluginMetadata.generated.h` |
| `Classes/AppsFlyer/AppsFlyerRpc.{h,cpp}`, `AppsFlyerRpcWorker.cpp` | Hand-written transport: `executeRpc`, single FIFO worker, JNI / Obj-C++ calls, JSON codec, event demux, listener registration |
| `Classes/AppsFlyer/AppsFlyerTask*.h/.cpp`, `AppsFlyerResult.h`, `AppsFlyerDeepLinkData.h`, `AppsFlyerXMacro.h` | Task / result types, deep-link data, event-name constants |
| `proj.android-studio/app/src/main/kotlin/com/appsflyer/cocos2dx/rpc/` | Android Kotlin bridge (`AppsFlyerCocosRpcBridge`) over `af-android-plugin-bridge` |
| `proj.ios_mac/ios/rpc/` | iOS Swift / Obj-C++ bridge over `AppsFlyerRPC`, plus `AppsFlyerCocosAttribution` (UIKit link buffer) |
| `schema/` | Pinned RPC schema (`appsflyer-plugins-rpc-schema.json`, `rpc-schema.version`) |
| `tools/af-schema-compiler/`, `scripts/codegen/` | C++ code generator and its runner |
| `version/` | Canonical version pins (`plugin-version.json`, `ios-spm-versions.json`, `android-sdk-versions.json`, `cocos2d-engine.lock.json`) |
| `tests/af-task/` | Headless C++ tests (`AF_RPC_HEADLESS_TEST`, Android platform stubs) |
| `Classes/AppDelegate.cpp`, `Classes/AfQa/`, `Classes/HelloWorldScene.cpp`, `Resources/af-qa.env` | Sample / QA app (automatic QA flow and QA buttons) |
| `.af-e2e/`, `.af-smoke/` | Device E2E and RC smoke test plans |
| `.github/workflows/` | `lint-test-build.yml` (PR CI), `rc-release`, `rc-smoke`, `rc-smoke-gate`, `promote-release`, `production-release`, `android-e2e`, `ios-e2e` |
| `docs/`, `doc/RELEASE_USER_MANUAL.md` | Public integration guides (API, Android, iOS, SDK7 lifecycle, migration, QA) and the release operator manual |
| `.cursor/` | Existing Cursor rule and skill for the RC release pipeline |
| `internal-docs/` | Internal engineering docs. Only `features/` and `issue-cases/` are committed; everything else there stays local (see `.gitignore`) |

### Build and test

```bash
./scripts/run-af-task-tests.sh                                                     # headless C++ tests
(cd proj.android-studio && ./gradlew :AppsFlyerCocos2dX:testDebugUnitTest)          # Kotlin bridge JVM tests
./scripts/verify-version-consistency.sh                                             # version pins
./scripts/verify-schema-codegen.sh                                                  # generated code matches schema
(cd proj.android-studio && ./gradlew -PPROP_APP_ABI=x86 :AppsFlyerCocos2dX:assembleDebug)   # Android build
cmake -B build-ios -GXcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphonesimulator -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.6
./scripts/setup-ios-spm.sh build-ios && xcodebuild -project build-ios/AppsFlyerCocos2dX.xcodeproj -scheme AppsFlyerCocos2dX -configuration Debug -sdk iphonesimulator CODE_SIGNING_ALLOWED=NO
```

The sample builds need the cocos2d-x 4.0 engine in `cocos2d/` (`./scripts/cocos-fetch-engine.sh`). After a schema change, run `./scripts/codegen/run.sh` and commit `Classes/AppsFlyer/generated/`. Releases go through the RC pipeline described in `doc/RELEASE_USER_MANUAL.md` (RC-PREP → RC-CI → RC-E2E → RC-PUBLISH → RC-SMOKE → RC-PROMOTE → RC-RELEASE).

## AI delivery workflow

The feature delivery workflow (Alice PM → Bob/Erin → Dave) is described in `.claude/WORKFLOW.md`.

### Starting a feature

To start the full feature delivery workflow, use the slash command:

```
/af-ship <short description>
```

Variants: `/af-ship-from-prd <notion-url-or-path>` and `/af-ship-from-tech-design <notion-url-or-path>`. `/af-quiz-me` builds a quiz from a tech design and the feature catalog (output goes to the gitignored `output.af-quiz-me/`).

This invokes Alice, who writes a PRD, coordinates Bob and Erin if needed, and
manages Dave through tech design, implementation, and feature documentation.
Nothing else triggers the full workflow — all other requests go directly to the
relevant skill.

### Direct invocation

For everything outside of feature delivery, invoke skills directly:

| Task | Invoke |
|------|--------|
| Code question, architecture, implementation | `dave-cocos2dx-engineer` |
| Maintenance task (see list below) | `dave-cocos2dx-engineer` |
| Platform API research, version behavior | `bob-cocos2dx-researcher` |
| Payload analysis, field mapping, schema review | `erin-cocos2dx-analyst` |

The RC release pipeline itself is operated with the existing `.cursor/skills/rc-release/SKILL.md` and `doc/RELEASE_USER_MANUAL.md`, not with `/af-ship`.

### Feature catalog

`internal-docs/features/` holds one `F-NNN-<slug>.md` per capability (generated API, RPC transport, native bridges, listeners, build / CI / release), with call chains and wire methods verified against `master`. Start from `internal-docs/features/INDEX.md` (includes a public-method → feature lookup with the Android and iOS wire method of every `AppsFlyerX` call) and `internal-docs/features/DIAGRAM.md`; new docs follow `internal-docs/features/TEMPLATE.md`. Regenerate or extend with `.claude/prompts/generate-feature-catalog.md`. The issue-case bank (`internal-docs/issue-cases/`) has not been generated yet — `.claude/prompts/generate-issue-cases.md` builds it.

## Maintenance bypass

The following do not require a PRD or Alice review — invoke Dave directly:

- Version bumps across all version surfaces via `scripts/update-plugin-versions.sh` (`version/plugin-version.json`, `version/ios-spm-versions.json`, `version/android-sdk-versions.json`, `schema/rpc-schema.version`, `proj.android-studio/app/build.gradle`, README "built for" line, `docs/Android-README.md`, regenerated `AppsFlyerPluginMetadata.generated.h`), checked with `scripts/verify-version-consistency.sh`
- `CHANGELOG.md` updates
- Native SDK / bridge pin bumps (Android BOM and `af-android-plugin-bridge`, iOS `AppsFlyerRPC` / `AppsFlyerFramework-Static`) with no public `AppsFlyerX` API change
- Schema refresh plus `scripts/codegen/run.sh` when the regenerated facade adds, removes or changes no public `AppsFlyerX` method (a public API change goes through `/af-ship`)
- CI and release workflow or script fixes under `.github/` and `scripts/`
- Doc-only edits in `docs/`, `doc/`, `README.md` or `internal-docs/`
- Sample / QA app changes (`Classes/AppDelegate.*`, `Classes/AfQa/`, `Classes/HelloWorldScene.*`, `proj.*` sample project settings) and E2E / smoke plan changes (`.af-e2e/`, `.af-smoke/`) with no plugin API change
- Lint/formatting fixes, renames, dead-code removal, comment cleanup with no public API change

## Output contract

Every `/af-ship` deliverable must include:

- Alice PRD (`internal-docs/prds/`)
- Bob findings (if invoked, `internal-docs/researches/`)
- Erin payload impact (if invoked, `internal-docs/payloads/`)
- Dave tech design (`internal-docs/tech-designs/`)
- Dave implementation, with headless C++ tests (`tests/af-task/`) and Kotlin JVM tests where the bridge changes, regenerated code if the schema changed, and green `lint-test-build` checks
- Dave feature doc (`internal-docs/features/`)
- Alice sign-off at each phase

PRDs, research, payload and tech-design files are kept local by `.gitignore` (`internal-docs/*`); force-add one only when it should be shared in the PR.
