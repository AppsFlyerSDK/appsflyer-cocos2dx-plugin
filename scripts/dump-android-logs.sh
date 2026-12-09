#!/usr/bin/env bash
# Diagnostics when af-scenario-runner fails on Android (Cordova pattern).
set +e

PKG="${PACKAGE_NAME:-com.appsflyer.cocos2dX}"

echo "::group::Package / process (${PKG})"
adb shell "pm path ${PKG}" 2>&1
adb shell "ps -A | grep -E '${PKG}|cocos' || true" 2>&1
echo "::endgroup::"

echo "::group::adb logcat dump (last 500 lines)"
adb logcat -d -t 500
echo "::endgroup::"

exit 1