#!/usr/bin/env bash
# cocos2d-x 4.0 libcocos2dx lacks `namespace` required by AGP 8+ (CI clones a fresh tree).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
GRADLE="${ROOT}/cocos2d/cocos/platform/android/libcocos2dx/build.gradle"

if [[ ! -f "${GRADLE}" ]]; then
  echo "patch-cocos-android-for-agp8: no libcocos2dx build.gradle (skip)"
  exit 0
fi

if grep -q "namespace 'org.cocos2dx.lib'" "${GRADLE}"; then
  echo "libcocos2dx namespace already set"
  exit 0
fi

python3 - "${GRADLE}" <<'PY'
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text(encoding="utf-8")
needle = "android {"
if needle not in text:
    sys.exit("libcocos2dx build.gradle: missing android { block")
path.write_text(
    text.replace(needle, needle + "\n    namespace 'org.cocos2dx.lib'", 1),
    encoding="utf-8",
)
print("Added namespace org.cocos2dx.lib to libcocos2dx/build.gradle")
PY