#include "AppsFlyerTask.h"

#include "AppsFlyer/AppsFlyerRpc.h"
#include "AppsFlyerTaskState.h"

void AppsFlyerTaskState::addCompletion(AppsFlyerCompletion callback) {
    if (!callback) {
        return;
    }
    AppsFlyerResult snapshot;
    bool alreadyDone = false;
    {
        std::lock_guard<std::mutex> lock(mutex);
        if (done) {
            alreadyDone = true;
            snapshot = result;
        } else {
            pending.push_back(std::move(callback));
        }
    }
    if (alreadyDone) {
        appsflyer::detail::postOnGameThread([callback = std::move(callback), snapshot]() {
            callback(snapshot);
        });
    }
}

void AppsFlyerTaskState::finish(const AppsFlyerResult& finalResult) {
    std::vector<AppsFlyerCompletion> callbacks;
    {
        std::lock_guard<std::mutex> lock(mutex);
        if (done) {
            return;
        }
        done = true;
        result = finalResult;
        callbacks = std::move(pending);
    }
    // Defer continuations to the next game-thread turn so an in-flight completion
    // handler can return before the RPC worker blocks on main-queue work (iOS).
    for (auto& cb : callbacks) {
        if (!cb) {
            continue;
        }
        appsflyer::detail::postOnGameThread([cb = std::move(cb), finalResult]() { cb(finalResult); });
    }
}

AppsFlyerTask::AppsFlyerTask() : state_(std::make_shared<AppsFlyerTaskState>()) {}

AppsFlyerTask::AppsFlyerTask(std::shared_ptr<AppsFlyerTaskState> state)
    : state_(state ? std::move(state) : std::make_shared<AppsFlyerTaskState>()) {}

void AppsFlyerTask::whenComplete(AppsFlyerCompletion callback) {
    if (state_) {
        state_->addCompletion(std::move(callback));
    }
}

bool AppsFlyerTask::isDone() const {
    if (!state_) {
        return true;
    }
    std::lock_guard<std::mutex> lock(state_->mutex);
    return state_->done;
}
