#!/usr/bin/env bash
# CCFontAtlas stores iconv handle as void*; Xcode 16+ requires iconv_t for iconv/iconv_close.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HEADER="${ROOT}/cocos2d/cocos/2d/CCFontAtlas.h"

if [[ ! -f "${HEADER}" ]]; then
  echo "patch-cocos-ios-iconv: no CCFontAtlas.h (skip)"
  exit 0
fi

if grep -q 'iconv_t _iconv' "${HEADER}"; then
  echo "CCFontAtlas iconv patch already applied"
  exit 0
fi

python3 - "${HEADER}" <<'PY'
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text(encoding="utf-8")
if "iconv_t _iconv" in text:
    raise SystemExit(0)
old_member = "    void* _iconv = nullptr;"
new_member = "    iconv_t _iconv = nullptr;"
if old_member not in text:
    sys.exit("CCFontAtlas.h: expected void* _iconv member")
if "#include <iconv.h>" not in text:
    anchor = '#include "renderer/CCTexture2D.h"\n'
    if anchor not in text:
        sys.exit("CCFontAtlas.h: missing CCTexture2D include anchor")
    text = text.replace(anchor, anchor + "\n#include <iconv.h>\n", 1)
text = text.replace(old_member, new_member, 1)
path.write_text(text, encoding="utf-8")
print("Patched CCFontAtlas.h: iconv_t _iconv + iconv.h")
PY