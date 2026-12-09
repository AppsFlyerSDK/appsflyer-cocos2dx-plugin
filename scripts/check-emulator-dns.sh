#!/usr/bin/env bash
# DNS precheck for Android emulator E2E/smoke (from Cordova CI; ICMP/ping is unreliable on slirp).
set -euo pipefail

adb shell 'getprop net.dns1; getprop net.dns2' || true
adb shell 'nslookup oyoxfj.conversions.appsflyersdk.com 2>&1 | head -5' || {
  sleep 10
  adb shell 'nslookup oyoxfj.conversions.appsflyersdk.com 2>&1 | head -5'
} || {
  echo "::error::Emulator DNS cannot resolve AppsFlyer hosts"
  exit 1
}