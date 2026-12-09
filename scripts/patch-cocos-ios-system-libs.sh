#!/usr/bin/env bash
# Cocos iOS CMake lists /usr/lib/libz.dylib and libiconv.dylib; those paths are absent on macOS 15+ / Xcode 16 runners.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CMAKE_FILE="${ROOT}/cocos2d/cmake/Modules/CocosConfigDepend.cmake"

if [[ ! -f "${CMAKE_FILE}" ]]; then
  echo "patch-cocos-ios-system-libs: no CocosConfigDepend.cmake (skip)"
  exit 0
fi

if ! grep -q '"/usr/lib/libz.dylib"' "${CMAKE_FILE}"; then
  echo "patch-cocos-ios-system-libs: already applied (skip)"
  exit 0
fi

python3 - "${CMAKE_FILE}" <<'PY'
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text(encoding="utf-8")
old = (
    '            find_library(WEBKIT_LIBRARY WebKit)\n'
    '            list(APPEND PLATFORM_SPECIFIC_LIBS\n'
    '                 ${UIKIT_LIBRARY}\n'
    '                 ${OPENGLES_LIBRARY}\n'
    '                 ${CORE_MOTION_LIBRARY}\n'
    '                 ${AVKIT_LIBRARY}\n'
    '                 ${CORE_MEDIA_LIBRARY}\n'
    '                 ${CORE_TEXT_LIBRARY}\n'
    '                 ${SECURITY_LIBRARY}\n'
    '                 ${CORE_GRAPHICS_LIBRARY}\n'
    '                 ${AV_FOUNDATION_LIBRARY}\n'
    '                 ${WEBKIT_LIBRARY}\n'
    '                 ${COCOS_APPLE_LIBS}\n'
    '                 "/usr/lib/libz.dylib"\n'
    '                 "/usr/lib/libiconv.dylib"\n'
    '                 )\n'
)
new = (
    '            find_library(WEBKIT_LIBRARY WebKit)\n'
    '            find_library(ZLIB_LIBRARY z)\n'
    '            find_library(ICONV_LIBRARY iconv)\n'
    '            list(APPEND PLATFORM_SPECIFIC_LIBS\n'
    '                 ${UIKIT_LIBRARY}\n'
    '                 ${OPENGLES_LIBRARY}\n'
    '                 ${CORE_MOTION_LIBRARY}\n'
    '                 ${AVKIT_LIBRARY}\n'
    '                 ${CORE_MEDIA_LIBRARY}\n'
    '                 ${CORE_TEXT_LIBRARY}\n'
    '                 ${SECURITY_LIBRARY}\n'
    '                 ${CORE_GRAPHICS_LIBRARY}\n'
    '                 ${AV_FOUNDATION_LIBRARY}\n'
    '                 ${WEBKIT_LIBRARY}\n'
    '                 ${COCOS_APPLE_LIBS}\n'
    '                 ${ZLIB_LIBRARY}\n'
    '                 ${ICONV_LIBRARY}\n'
    '                 )\n'
)
if old not in text:
    sys.exit("CocosConfigDepend.cmake: expected iOS /usr/lib zlib+iconv link lines")
path.write_text(text.replace(old, new, 1), encoding="utf-8")
print("Patched CocosConfigDepend.cmake: iOS zlib/iconv via find_library")
PY