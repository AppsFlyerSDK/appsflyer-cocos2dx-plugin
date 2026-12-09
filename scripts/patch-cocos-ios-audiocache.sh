#!/usr/bin/env bash
# Xcode 16 / libc++: AudioCache.h uses std::function without #include <functional>.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HEADER="${ROOT}/cocos2d/cocos/audio/apple/AudioCache.h"

if [[ ! -f "${HEADER}" ]]; then
  echo "patch-cocos-ios-audiocache: no AudioCache.h (skip)"
  exit 0
fi

if grep -q '#include <functional>' "${HEADER}"; then
  echo "AudioCache.h functional include already present"
  exit 0
fi

python3 - "${HEADER}" <<'PY'
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text(encoding="utf-8")
anchor = "#include <vector>\n"
if anchor not in text:
    sys.exit("AudioCache.h: missing vector include anchor")
text = text.replace(anchor, anchor + "#include <functional>\n", 1)
path.write_text(text, encoding="utf-8")
print("Added #include <functional> to AudioCache.h")
PY