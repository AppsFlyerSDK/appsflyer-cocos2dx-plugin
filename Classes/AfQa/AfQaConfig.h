#ifndef AfQaConfig_h
#define AfQaConfig_h

#include <string>

namespace afqa {

struct QaCredentials {
    std::string devKey;
    std::string appId;
    bool loaded{false};
};

// Loads DEV_KEY and APP_ID from bundled af-qa.env (mobile) or repo .env (desktop).
QaCredentials loadCredentials();

} // namespace afqa

#endif