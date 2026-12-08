#ifndef AppsFlyerRpcWorker_h
#define AppsFlyerRpcWorker_h

#include <functional>

namespace appsflyer {
namespace detail {

/// Schedules outbound RPC work on a single background thread (FIFO).
bool postRpcWork(std::function<void()> job);

} // namespace detail
} // namespace appsflyer

#endif