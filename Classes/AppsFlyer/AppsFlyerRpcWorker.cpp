#include "AppsFlyerRpcWorker.h"

#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

namespace appsflyer {
namespace detail {

namespace {

struct RpcWorkQueue {
    std::mutex mutex;
    std::condition_variable wake;
    std::deque<std::function<void()>> jobs;
    bool stopping = false;

    void runLoop() {
        for (;;) {
            std::function<void()> job;
            {
                std::unique_lock<std::mutex> lock(mutex);
                wake.wait(lock, [this] { return stopping || !jobs.empty(); });
                if (stopping) {
                    return;
                }
                job = std::move(jobs.front());
                jobs.pop_front();
            }
            if (job) {
                job();
            }
        }
    }
};

RpcWorkQueue& rpcWorkQueue() {
    static RpcWorkQueue* queue = []() {
        auto* q = new RpcWorkQueue();
        std::thread([q] { q->runLoop(); }).detach();
        return q;
    }();
    return *queue;
}

} // namespace

bool postRpcWork(std::function<void()> job) {
    if (!job) {
        return false;
    }
    RpcWorkQueue& queue = rpcWorkQueue();
    {
        std::lock_guard<std::mutex> lock(queue.mutex);
        if (queue.stopping) {
            return false;
        }
        queue.jobs.push_back(std::move(job));
    }
    queue.wake.notify_one();
    return true;
}

} // namespace detail
} // namespace appsflyer