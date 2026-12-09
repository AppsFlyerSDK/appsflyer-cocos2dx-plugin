#!/usr/bin/env bash
# Cocos download-deps.py requires Python 2; fetch 3rd-party prebuilts with Python 3 instead.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
COCOS_DIR="${ROOT}/cocos2d"
CONFIG_JSON="${COCOS_DIR}/external/config.json"
EXTERNAL_DIR="${COCOS_DIR}/external"
VERSION_JSON="${EXTERNAL_DIR}/version.json"

if [[ ! -f "${CONFIG_JSON}" ]]; then
  echo "cocos-download-external-deps: no ${CONFIG_JSON} (skip)"
  exit 0
fi

python3 - "$COCOS_DIR" "$CONFIG_JSON" "$EXTERNAL_DIR" "$VERSION_JSON" <<'PY'
import json
import os
import shutil
import sys
import urllib.request
import zipfile
from pathlib import Path

cocos_dir, config_path, external_dir, version_path = map(Path, sys.argv[1:5])
config = json.loads(config_path.read_text(encoding="utf-8"))
current_version = config["version"]
repo_name = config["repo_name"]
repo_parent = config["repo_parent"].rstrip("/") + "/"
zip_name = f"{current_version}.zip"
url = f"{repo_parent}{repo_name}/archive/{zip_name}"

if version_path.is_file():
    try:
        data = json.loads(version_path.read_text(encoding="utf-8"))
        installed = data.get("prebuilt_libs_version") or data.get("version")
        if installed == current_version:
            print(f"cocos external deps already at {current_version}")
            raise SystemExit(0)
    except json.JSONDecodeError:
        pass

print(f"==> Downloading cocos external libs ({zip_name}) from {url}")
zip_path = cocos_dir / zip_name
with urllib.request.urlopen(url, timeout=600) as resp, zip_path.open("wb") as out:
    shutil.copyfileobj(resp, out)

extract_root = cocos_dir / f"{repo_name}-{current_version}"
if extract_root.exists():
    shutil.rmtree(extract_root)
extract_root.mkdir(parents=True)

print("==> Extracting (this may take a minute)...")
with zipfile.ZipFile(zip_path) as zf:
    zf.extractall(cocos_dir)

if not external_dir.is_dir():
    external_dir.mkdir(parents=True)

keep = {"config.json"}
for child in external_dir.iterdir():
    if child.name in keep:
        continue
    if child.is_dir():
        shutil.rmtree(child)
    else:
        child.unlink()

print("==> Copying into external/")
for item in extract_root.iterdir():
    dest = external_dir / item.name
    if item.is_dir():
        shutil.copytree(item, dest, dirs_exist_ok=True)
    else:
        shutil.copy2(item, dest)

move_dirs = config.get("move_dirs") or {}
for src_name, dest_parent in move_dirs.items():
    src = external_dir / src_name
    if not src.exists():
        continue
    dest_parent_path = cocos_dir / dest_parent
    dest = dest_parent_path / src_name
    dest_parent_path.mkdir(parents=True, exist_ok=True)
    if dest.exists():
        shutil.rmtree(dest) if dest.is_dir() else dest.unlink()
    shutil.move(str(src), str(dest))

if extract_root.exists():
    shutil.rmtree(extract_root)
zip_path.unlink(missing_ok=True)
print(f"==> cocos external deps ready ({current_version})")
PY