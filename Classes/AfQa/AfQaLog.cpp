#include "AfQaLog.h"

#include "HelloWorldScene.h"
#include "cocos2d.h"
#include "platform/CCFileUtils.h"

#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <string>

#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include <android/log.h>
#endif

namespace afqa {

namespace {

std::mutex& logMutex() {
    static std::mutex m;
    return m;
}

void appendToQaFile(const std::string& line) {
    const std::string path = cocos2d::FileUtils::getInstance()->getWritablePath() + "af_qa_logs.txt";
    std::lock_guard<std::mutex> lock(logMutex());
    FILE* f = fopen(path.c_str(), "a");
    if (!f) {
        return;
    }
    fputs(line.c_str(), f);
    fputs("\n", f);
    fclose(f);
}

void emitToPlatformConsole(const std::string& line) {
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
    __android_log_print(ANDROID_LOG_INFO, "AF_QA", "%s", line.c_str());
#else
    // Xcode / simulator / desktop — visible in IDE console and `simctl`/`log` streams.
    fputs(line.c_str(), stdout);
    fputc('\n', stdout);
    fflush(stdout);
#endif
    cocos2d::log("%s", line.c_str());
}

} // namespace

void resetQaLogFile() {
    const std::string path = cocos2d::FileUtils::getInstance()->getWritablePath() + "af_qa_logs.txt";
    std::lock_guard<std::mutex> lock(logMutex());
    FILE* f = fopen(path.c_str(), "w");
    if (f) {
        fclose(f);
    }
}

void logLine(const char* tag, const char* message) {
    const std::string line = std::string("[AF_QA][") + tag + "] " + message;
    emitToPlatformConsole(line);
    HelloWorld::appendEventLog(line);
    appendToQaFile(line);
}

void logf(const char* tag, const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    logLine(tag, buf);
}

void logCallback(const char* callbackName, const char* message) {
    const std::string tag = std::string("CALLBACK][") + callbackName;
    logLine(tag.c_str(), message);
}

} // namespace afqa