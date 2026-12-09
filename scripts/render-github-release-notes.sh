#!/usr/bin/env bash
# Print GitHub release body for a plugin version: CHANGELOG section if non-empty,
# else a generic native SDK bump message from version/plugin-version.json.
#
# Usage: ./scripts/render-github-release-notes.sh <plugin_version>
# Example: ./scripts/render-github-release-notes.sh 7.1.0
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
VERSION="${1:?plugin version (X.Y.Z or X.Y.Z-rcN)}"
PV="${ROOT}/version/plugin-version.json"
CHANGELOG="${ROOT}/CHANGELOG.md"

if [[ ! -f "$PV" ]]; then
  echo "::error::Missing $PV" >&2
  exit 1
fi

ANDROID_BOM="$(jq -r '.androidSdkBomVersion // empty' "$PV")"
IOS_FW="$(jq -r '.iosFrameworkVersion // empty' "$PV")"
IOS_RPC="$(jq -r '.iosRpcVersion // empty' "$PV")"
PLUGIN="$(jq -r '.pluginVersion // empty' "$PV")"

if [[ -z "$ANDROID_BOM" || -z "$IOS_FW" ]]; then
  echo "::error::plugin-version.json missing androidSdkBomVersion or iosFrameworkVersion" >&2
  exit 1
fi

generic_body() {
  cat <<EOF
- Android SDK has been updated to ${ANDROID_BOM}.
- iOS SDK has been updated to ${IOS_FW}.
EOF
  if [[ -n "$IOS_RPC" && "$IOS_RPC" != "$IOS_FW" ]]; then
    echo "- iOS AppsFlyerRPC has been updated to ${IOS_RPC}."
  fi
}

if [[ ! -f "$CHANGELOG" ]]; then
  generic_body
  exit 0
fi

set +e
CHANGELOG_BODY="$(python3 - "$VERSION" "$CHANGELOG" <<'PY'
import pathlib
import sys

version, path_s = sys.argv[1:3]
text = pathlib.Path(path_s).read_text(encoding="utf-8")
heading = f"## {version}"
lines = text.splitlines()
start = None
for i, line in enumerate(lines):
    if line.strip() == heading:
        start = i + 1
        break

def has_notes(body: str) -> bool:
    for line in body.splitlines():
        s = line.strip()
        if not s:
            continue
        if s.startswith("-") and len(s) > 1:
            return True
        if s.startswith("*") and len(s) > 1:
            return True
        if not s.startswith("#"):
            return True
    return False

if start is not None:
    section = []
    for line in lines[start:]:
        if line.startswith("## "):
            break
        section.append(line)
    body = "\n".join(section).strip()
    if has_notes(body):
        print(body)
        sys.exit(0)

sys.exit(2)
PY
)"
CHANGELOG_RC=$?
set -e

if [[ "$CHANGELOG_RC" -eq 0 ]]; then
  printf '%s\n' "$CHANGELOG_BODY"
elif [[ "$CHANGELOG_RC" -eq 2 ]]; then
  generic_body
else
  echo "$CHANGELOG_BODY" >&2
  exit "$CHANGELOG_RC"
fi