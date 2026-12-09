#ifndef AfQaAutoRun_h
#define AfQaAutoRun_h

namespace afqa {

// Contract auto-run: listeners → pre-start APIs → init → session-ready → start → post-start → events.
void startQaSdkFlow();

} // namespace afqa

#endif