#ifndef AfQaLog_h
#define AfQaLog_h

namespace afqa {

void resetQaLogFile();
void logLine(const char* tag, const char* message);
void logf(const char* tag, const char* fmt, ...);
void logCallback(const char* callbackName, const char* message);

} // namespace afqa

#define AF_QA_LOG(tag, fmt, ...) afqa::logf(tag, fmt, ##__VA_ARGS__)

#endif