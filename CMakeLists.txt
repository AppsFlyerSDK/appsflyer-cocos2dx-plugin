#/****************************************************************************
# Copyright (c) 2013-2014 cocos2d-x.org
# Copyright (c) 2015-2017 Chukong Technologies Inc.
#
# http://www.cocos2d-x.org
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.

# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
# ****************************************************************************/

cmake_minimum_required(VERSION 3.6)

set(APP_NAME AppsFlyerCocos2dX)

project(${APP_NAME} LANGUAGES CXX C)
set(CMAKE_XCODE_GENERATE_SCHEME TRUE)

set(COCOS2DX_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cocos2d)
set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

# Print the values
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "COCOS2DX_ROOT_PATH: ${COCOS2DX_ROOT_PATH}")
message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")
message(STATUS "COCOS2DX_ROOT_PATH: ${COCOS2DX_ROOT_PATH}")
message(STATUS "Is ANDROID?: ${ANDROID}")

include(CocosBuildSet)
add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)

# record sources, headers, resources...
set(GAME_SOURCE)
set(GAME_HEADER)

set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
    )
if(APPLE OR WINDOWS)
    cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})
endif()

# add cross-platforms source files and header files
list(APPEND GAME_SOURCE
     Classes/AppDelegate.cpp
     Classes/AfQa/AfQaLog.cpp
     Classes/AfQa/AfQaConfig.cpp
     Classes/AfQa/AfQaAutoRun.cpp
     Classes/HelloWorldScene.cpp
     Classes/AppsFlyer/AppsFlyerRpc.cpp
     Classes/AppsFlyer/generated/AppsFlyerRpcSchema.generated.cpp
     Classes/AppsFlyer/AppsFlyerTask.cpp
)

list(APPEND GAME_HEADER
     Classes/AppDelegate.h
     Classes/HelloWorldScene.h
     Classes/AppsFlyer/AppsFlyerX.h
     Classes/AppsFlyer/AppsFlyerDeepLinkData.h
     Classes/AppsFlyer/AppsFlyerXMacro.h
)

if(ANDROID)
    # change APP_NAME to the share library name for Android, it's value depend on AndroidManifest.xml
    set(APP_NAME AppsFlyerCocos2dX)
    list(APPEND GAME_SOURCE
         proj.android-studio/app/jni/hellocpp/main.cpp
         )
elseif(LINUX)
    list(APPEND GAME_SOURCE
         proj.linux/main.cpp
         )
elseif(WINDOWS)
    list(APPEND GAME_HEADER
         proj.win32/main.h
         proj.win32/resource.h
         )
    list(APPEND GAME_SOURCE
         proj.win32/main.cpp
         proj.win32/game.rc
         ${common_res_files}
         )
elseif(APPLE)
    if(NOT IOS)
        message(FATAL_ERROR
            "macOS desktop is not supported in SDK 7. Generate an iOS project instead, e.g.\n"
            "  cmake -B build-ios-rpc -GXcode -DCMAKE_SYSTEM_NAME=iOS "
            "-DCMAKE_OSX_SYSROOT=iphonesimulator -DCMAKE_OSX_DEPLOYMENT_TARGET=15.6")
    endif()
    list(APPEND GAME_SOURCE
         proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.mm
         proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.swift
         proj.ios_mac/ios/rpc/AppsFlyerCocosAttribution.swift
         )
    list(APPEND GAME_HEADER
         proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.h
         proj.ios_mac/ios/AppController.h
         proj.ios_mac/ios/RootViewController.h
         )

    set(APP_UI_RES
        proj.ios_mac/ios/LaunchScreen.storyboard
        proj.ios_mac/ios/LaunchScreenBackground.png
        proj.ios_mac/ios/Images.xcassets
        )

    list(APPEND GAME_SOURCE
         proj.ios_mac/ios/main.m
         proj.ios_mac/ios/AppController.mm
         proj.ios_mac/ios/RootViewController.mm
         proj.ios_mac/ios/Prefix.pch
         proj.ios_mac/ios/SwiftBridge.swift
         ${APP_UI_RES}
         )
    list(APPEND GAME_SOURCE ${common_res_files})
endif()

# mark app complie info and libs info
set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
    )
if(APPLE AND IOS)
    enable_language(Swift)
    set(CMAKE_Swift_LANGUAGE_VERSION 5.9)
    set(_ios_swift_rpc_sources
        proj.ios_mac/ios/rpc/AppsFlyerCocosRpcBridge.swift
        proj.ios_mac/ios/rpc/AppsFlyerCocosAttribution.swift
        proj.ios_mac/ios/SwiftBridge.swift
    )
    set_source_files_properties(${_ios_swift_rpc_sources} PROPERTIES LANGUAGE Swift)
endif()

if(NOT ANDROID)
    add_executable(${APP_NAME} ${all_code_files})
else()
    add_library(${APP_NAME} SHARED ${all_code_files})
    add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos/platform/android ${ENGINE_BINARY_PATH}/cocos/platform)
    target_link_libraries(${APP_NAME} -Wl,--whole-archive cpp_android_spec -Wl,--no-whole-archive)
endif()

target_link_libraries(${APP_NAME} cocos2d)
target_include_directories(${APP_NAME}
        PRIVATE Classes
        PRIVATE ${COCOS2DX_ROOT_PATH}/cocos/audio/include/
)
if(APPLE AND IOS)
    target_include_directories(${APP_NAME} PRIVATE proj.ios_mac/ios/rpc)
    # Sample QA app: skip push permission prompt; enable simctl -deepLinkURL E2E replay.
    target_compile_definitions(${APP_NAME} PRIVATE AF_QA_SAMPLE=1)
endif()

# iOS SDK 7 RPC (AppsFlyerRPC via SwiftPM — run scripts/setup-ios-spm.sh after cmake)
if(APPLE AND IOS)
    target_link_libraries(${APP_NAME}
        "-framework AdSupport"
        "-framework AdServices"
        "-framework StoreKit"
    )

    set_target_properties(${APP_NAME} PROPERTIES
        XCODE_ATTRIBUTE_ALWAYS_EMBED_SWIFT_STANDARD_LIBRARIES "$(inherited)"
        XCODE_ATTRIBUTE_LD_RUNPATH_SEARCH_PATHS "$(inherited) @executable_path/Frameworks"
        XCODE_ATTRIBUTE_SWIFT_VERSION "5.9"
        XCODE_ATTRIBUTE_PRODUCT_MODULE_NAME "${APP_NAME}"
        XCODE_ATTRIBUTE_SWIFT_OBJC_INTERFACE_HEADER_NAME "${APP_NAME}-Swift.h"
        XCODE_ATTRIBUTE_SWIFT_OBJC_BRIDGING_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/ios/AppsFlyerCocos2dX-Bridging-Header.h"
        XCODE_ATTRIBUTE_OTHER_LDFLAGS "$(inherited) -ObjC"
    )

    # SwiftPM package wiring is applied by scripts/setup-ios-spm.sh after CMake generates the project.
endif()

# mark app resources
setup_cocos_app_config(${APP_NAME})
if(APPLE)
    # Prefer -clonedSourcePackagesDirPath under the build dir when resolving SPM (setup-ios-spm.sh).
    set_target_properties(${APP_NAME} PROPERTIES RESOURCE "${APP_UI_RES}")
    if(IOS)
        #cocos_pak_xcode(${APP_NAME} INFO_PLIST "iOSBundleInfo.plist.in")
        # set_xcode_property(${APP_NAME} ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon")
        # Set signing configuration
        set_xcode_property(${APP_NAME} CODE_SIGN_STYLE "Automatic")
        set_xcode_property(${APP_NAME} DEVELOPMENT_TEAM "")
        set_xcode_property(${APP_NAME} CODE_SIGN_IDENTITY "Apple Development")
        set_xcode_property(${APP_NAME} CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/AppsFlyerCocos2dX-mobile.entitlements")
        set_xcode_property(${APP_NAME} PRODUCT_BUNDLE_IDENTIFIER "com.appsflyer.cocos2dX")
        set_xcode_property(${APP_NAME} INFOPLIST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/proj.ios_mac/ios/Info.plist")

        # Info.plist fields
        set_target_properties(${APP_NAME} PROPERTIES
            MACOSX_BUNDLE_BUNDLE_NAME "AppsFlyerCocos2dX"
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.appsflyer.AppsFlyerCocos2dX"
        )
        set_xcode_property(${APP_NAME} INFOPLIST_KEY_CFBundleDisplayName "AppsFlyer Cocos2dX")
    endif()
elseif(WINDOWS)
    cocos_copy_target_dll(${APP_NAME})
endif()

if(LINUX OR WINDOWS)
    set(APP_RES_DIR "$<TARGET_FILE_DIR:${APP_NAME}>/Resources")
    cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
endif()
