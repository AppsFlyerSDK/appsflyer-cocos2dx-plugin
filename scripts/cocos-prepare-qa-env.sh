#!/usr/bin/env bash
# Write repo .env from ENV_FILE and mirror into Resources/af-qa.env for APK/IPA bundling.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
ENV_DEST="${ROOT}/.env"
RESOURCES_DOTENV="${ROOT}/Resources/.env"
RESOURCES_BUNDLE_ENV="${ROOT}/Resources/af-qa.env"

if [[ -n "${ENV_FILE:-}" ]]; then
  printf '%s\n' "$ENV_FILE" > "$ENV_DEST"
elif [[ -f "${ROOT}/.af-e2e/env.example" && ! -f "$ENV_DEST" ]]; then
  echo "::notice::No ENV_FILE; copy .af-e2e/env.example to .env for local runs"
fi

if [[ -f "$ENV_DEST" ]]; then
  mkdir -p "${ROOT}/Resources"
  cp "$ENV_DEST" "$RESOURCES_DOTENV"
  # Non-hidden name — Android packages assets/af-qa.env; dotfiles are stripped from the APK.
  cp "$ENV_DEST" "$RESOURCES_BUNDLE_ENV"
fi