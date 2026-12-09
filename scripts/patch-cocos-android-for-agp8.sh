#!/usr/bin/env bash
# cocos2d-x 4.0 libcocos2dx: AGP 8+ needs namespace + buildFeatures.aidl for IGameTuningService.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
GRADLE="${ROOT}/cocos2d/cocos/platform/android/libcocos2dx/build.gradle"

if [[ ! -f "${GRADLE}" ]]; then
  echo "patch-cocos-android-for-agp8: no libcocos2dx build.gradle (skip)"
  exit 0
fi

if grep -q "namespace 'org.cocos2dx.lib'" "${GRADLE}" && grep -qE 'aidl\s+(true|= true)' "${GRADLE}"; then
  echo "libcocos2dx AGP8 patches already applied"
  exit 0
fi

python3 - "${GRADLE}" <<'PY'
import pathlib
import re
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text(encoding="utf-8")
changed = False

if "namespace 'org.cocos2dx.lib'" not in text:
    needle = "android {"
    if needle not in text:
        sys.exit("libcocos2dx build.gradle: missing android { block")
    text = text.replace(needle, needle + "\n    namespace 'org.cocos2dx.lib'", 1)
    changed = True
    print("Added namespace org.cocos2dx.lib")

if not re.search(r"aidl\s+(true|= true)", text):
  insert = "\n    buildFeatures {\n        aidl = true\n    }\n"
  if "namespace 'org.cocos2dx.lib'" in text:
    text = text.replace("namespace 'org.cocos2dx.lib'", "namespace 'org.cocos2dx.lib'" + insert, 1)
  else:
    text = text.replace("android {", "android {" + insert, 1)
  changed = True
  print("Enabled buildFeatures.aidl for libcocos2dx")

if changed:
    path.write_text(text, encoding="utf-8")
else:
    print("No libcocos2dx AGP8 patches needed")
PY