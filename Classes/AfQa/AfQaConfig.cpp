#include "AfQaConfig.h"

#include "AfQaLog.h"
#include "platform/CCFileUtils.h"

#include <cctype>
#include <sstream>
#include <unordered_map>

namespace afqa {

namespace {

std::unordered_map<std::string, std::string> parseDotEnv(const std::string& text) {
    std::unordered_map<std::string, std::string> out;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        const auto eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        while (!key.empty() && std::isspace(static_cast<unsigned char>(key.back()))) {
            key.pop_back();
        }
        while (!val.empty() && std::isspace(static_cast<unsigned char>(val.front()))) {
            val.erase(val.begin());
        }
        if (!val.empty() && val.front() == '"' && val.back() == '"') {
            val = val.substr(1, val.size() - 2);
        }
        out[key] = val;
    }
    return out;
}

} // namespace

QaCredentials loadCredentials() {
    QaCredentials creds;
    auto* fs = cocos2d::FileUtils::getInstance();
    // Mobile bundles ship `af-qa.env` (not `.env` — Android AAPT drops dotfiles from assets; CMake
    // resource globs skip dotfiles on iOS). Dev/desktop may still use repo `.env`.
    static const char* kEnvCandidates[] = {
        "af-qa.env",
        "Resources/af-qa.env",
        ".env",
        "Resources/.env",
    };
    std::string raw;
    for (const char* path : kEnvCandidates) {
        raw = fs->getStringFromFile(path);
        if (!raw.empty()) {
            break;
        }
    }
    if (raw.empty()) {
        AF_QA_LOG("CONFIG",
                  "DEV_KEY missing — run ./scripts/cocos-prepare-qa-env.sh (writes Resources/af-qa.env "
                  "from .env or ENV_FILE)");
        return creds;
    }
    const auto map = parseDotEnv(raw);
    const auto devIt = map.find("DEV_KEY");
    if (devIt == map.end() || devIt->second.empty()) {
        AF_QA_LOG("CONFIG", "DEV_KEY missing");
        return creds;
    }
    creds.devKey = devIt->second;
    const auto appIt = map.find("APP_ID");
    if (appIt != map.end()) {
        creds.appId = appIt->second;
    }
    creds.loaded = true;
    return creds;
}

} // namespace afqa