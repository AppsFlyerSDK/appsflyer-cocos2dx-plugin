# GitHub Actions secret `ENV_FILE`

Multiline secret written to **`.env`** at the repo root; **`cocos-prepare-qa-env.sh`** mirrors it to **`Resources/af-qa.env`** (bundled in APK/IPA — Android does not package asset files whose names start with `.`).

Required keys:

```
DEV_KEY=<appsflyer-dev-key>
APP_ID=<ios-app-store-id>
```

Used by **Android E2E**, **iOS E2E**, and **RC Smoke** workflows (`cocos-prepare-qa-env.sh` on the build step).

Local workflow:

```bash
cp .af-e2e/env.example .env
# edit DEV_KEY= and APP_ID=
./scripts/cocos-prepare-qa-env.sh
```

The sample loads **`Resources/af-qa.env`** at runtime (see [`QA-E2E.md`](QA-E2E.md)). Root `.env` and `Resources/.env` are gitignored helpers only.

Template: [`.af-e2e/env.example`](../.af-e2e/env.example).