#include "AppsFlyer/generated/AppsFlyerRpcSchema.generated.h"
#include "AppsFlyer/generated/AppsFlyerPluginMetadata.generated.h"
#include "AppsFlyer/AppsFlyerDeepLinkData.h"
#include "AppsFlyer/AppsFlyerRpc.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <locale>
#include <sstream>
#include <string>
#include <mutex>
#include <thread>
#include <vector>

namespace {

std::atomic<int> g_gameThreadDepth{0};
std::vector<std::string> g_rpcCallOrder;

appsflyer::rpc::RpcResult successEnvelope() {
    appsflyer::rpc::RpcResult r;
    r.success = true;
    r.dataJson = "{\"success\":true}";
    return r;
}

appsflyer::rpc::RpcResult failureEnvelope() {
    appsflyer::rpc::RpcResult r;
    r.success = false;
    r.errorCode = 500;
    r.errorMessage = "mock failure";
    r.dataJson = "{\"success\":false}";
    return r;
}

void syncGameThread(const std::function<void()>& fn) {
    g_gameThreadDepth++;
    fn();
    g_gameThreadDepth--;
}

} // namespace

#define EXPECT(cond)                                                                               \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                   \
            std::exit(1);                                                                          \
        }                                                                                          \
    } while (0)

static void test_task_completes_on_game_thread() {
    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    appsflyer::detail::setRpcExecutorForTests(
        [](const std::string& method, const std::string&) -> appsflyer::rpc::RpcResult {
            g_rpcCallOrder.push_back(method);
            return successEnvelope();
        });

    std::atomic<bool> completed{false};
    appsflyer::isSessionReady([&completed](const AppsFlyerResult& r) {
        completed = true;
        EXPECT(r.success);
        EXPECT(g_gameThreadDepth.load() > 0);
    });

    for (int i = 0; i < 200 && !completed.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(completed.load());
    EXPECT(g_rpcCallOrder.size() == 1);
    EXPECT(g_rpcCallOrder[0] == "isSessionReady");
}

static void test_deep_link_register_rollback_on_failure() {
    appsflyer::detail::resetTestHooks();
    g_rpcCallOrder.clear();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    appsflyer::detail::setRpcExecutorForTests(
        [](const std::string& method, const std::string&) -> appsflyer::rpc::RpcResult {
            g_rpcCallOrder.push_back(method);
            if (method == "subscribeForDeepLink") {
                return failureEnvelope();
            }
            return successEnvelope();
        });

    bool firstCallback = false;
    appsflyer::setDeepLinkCallback([](appsflyer::DeepLinkData) { /* prior */ });

    std::atomic<bool> completed{false};
    appsflyer::registerDeepLinkListener(
        [&firstCallback](appsflyer::DeepLinkData) { firstCallback = true; },
        [&completed](const AppsFlyerResult& r) {
            completed = true;
            EXPECT(!r.success);
        });

    for (int i = 0; i < 400 && !completed.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(completed.load());
    EXPECT(!firstCallback);
    EXPECT(!appsflyer::deepLinkHandlerSnapshot());
}

static void test_chain_order_deep_link_before_init() {
    appsflyer::detail::resetTestHooks();
    g_rpcCallOrder.clear();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    appsflyer::detail::setRpcExecutorForTests(
        [](const std::string& method, const std::string&) -> appsflyer::rpc::RpcResult {
            g_rpcCallOrder.push_back(method);
            return successEnvelope();
        });

    std::atomic<int> step{0};
    appsflyer::registerDeepLinkListener([](appsflyer::DeepLinkData) {})
        .whenComplete([&step](const AppsFlyerResult& r) {
            EXPECT(r.success);
            step = 1;
            appsflyer::InitParams params;
            params.devKey = "key";
            appsflyer::init(params).whenComplete([&step](const AppsFlyerResult& r2) {
                EXPECT(r2.success);
                step = 2;
            });
        });

    for (int i = 0; i < 800 && step.load() < 2; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(step.load() == 2);
    EXPECT(g_rpcCallOrder.size() >= 3);
    EXPECT(g_rpcCallOrder[0] == "subscribeForDeepLink");
    EXPECT(g_rpcCallOrder[1] == "setPluginInfo");
    EXPECT(g_rpcCallOrder[2] == "init");
}

static void test_deep_link_status_normalization() {
    EXPECT(appsflyer::deepLinkStatusFromWire("FOUND") == appsflyer::DeepLinkStatus::Found);
    EXPECT(appsflyer::deepLinkStatusFromWire("found") == appsflyer::DeepLinkStatus::Found);
    EXPECT(appsflyer::deepLinkStatusFromWire("NOT_FOUND") == appsflyer::DeepLinkStatus::NotFound);
    EXPECT(appsflyer::deepLinkStatusFromWire("notFound") == appsflyer::DeepLinkStatus::NotFound);
    EXPECT(appsflyer::deepLinkStatusFromWire("ERROR") == appsflyer::DeepLinkStatus::Error);
    EXPECT(appsflyer::deepLinkStatusFromWire("failure") == appsflyer::DeepLinkStatus::Error);
}

static void test_decode_conversion_event_payload() {
    const std::string event =
        R"({"event":"onConversionDataSuccess","data":{"af_status":"Non-organic","campaign":"c1"}})";
    const cocos2d::ValueMap map = appsflyer::detail::decodeJsonObjectToValueMap(
        appsflyer::detail::extractJsonObjectField(event, "data"));
    EXPECT(map.count("af_status") == 1);
    EXPECT(map.at("af_status").asString() == "Non-organic");
    EXPECT(map.at("campaign").asString() == "c1");
}

static void test_unregister_deep_link_clears_cpp_handler() {
    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    appsflyer::detail::setRpcExecutorForTests(
        [](const std::string& method, const std::string&) -> appsflyer::rpc::RpcResult {
            return successEnvelope();
        });

    std::atomic<int> handlerCalls{0};
    std::atomic<bool> registered{false};
    std::atomic<bool> unregistered{false};

    appsflyer::registerDeepLinkListener([&](appsflyer::DeepLinkData) { handlerCalls++; })
        .whenComplete([&registered](const AppsFlyerResult& r) {
            EXPECT(r.success);
            registered = true;
        });

    for (int i = 0; i < 300 && !registered.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(registered.load());

    appsflyer::unregisterDeepLinkListener([&unregistered](const AppsFlyerResult& r) {
        EXPECT(r.success);
        unregistered = true;
    });

    for (int i = 0; i < 300 && !unregistered.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(unregistered.load());

    const std::string event =
        R"({"event":"onDeepLinking","data":{"status":"FOUND","deepLink":{"media_source":"qa"}}})";
    appsflyer::rpc::onNativeRpcEventFromBridge(event);

    for (int i = 0; i < 50; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(handlerCalls.load() == 0);
}

static void test_unregister_conversion_clears_cpp_handler() {
    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    appsflyer::detail::setRpcExecutorForTests(
        [](const std::string&, const std::string&) -> appsflyer::rpc::RpcResult { return successEnvelope(); });

    static std::atomic<int> successCalls{0};
    successCalls = 0;
    std::atomic<bool> unregistered{false};
    std::atomic<bool> registered{false};
    appsflyer::registerConversionListener(
        [](cocos2d::ValueMap) { successCalls++; }, [](cocos2d::ValueMap) {})
        .whenComplete([&registered](const AppsFlyerResult& r) {
            EXPECT(r.success);
            registered = true;
        });

    for (int i = 0; i < 400 && !registered.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(registered.load());

    appsflyer::unregisterConversionListener([&unregistered](const AppsFlyerResult& r) {
        EXPECT(r.success);
        unregistered = true;
    });
    for (int i = 0; i < 300 && !unregistered.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(unregistered.load());

    appsflyer::rpc::onNativeRpcEventFromBridge(
        R"({"event":"onConversionDataSuccess","data":{"af_status":"Organic"}})");

    for (int i = 0; i < 50; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(successCalls.load() == 0);
}

static bool trySetFrenchLocale(std::locale* outPrevious) {
    try {
        *outPrevious = std::locale::global(std::locale("fr_FR.UTF-8"));
        return true;
    } catch (...) {
        try {
            *outPrevious = std::locale::global(std::locale("fr_FR"));
            return true;
        } catch (...) {
            return false;
        }
    }
}

static void test_json_number_encoding_ignores_global_locale() {
    std::locale previous;
    const bool french = trySetFrenchLocale(&previous);
    struct LocaleGuard {
        std::locale saved;
        bool active;
        ~LocaleGuard() {
            if (active) {
                try {
                    std::locale::global(saved);
                } catch (...) {
                }
            }
        }
    } guard{previous, french};

    if (french) {
        std::ostringstream naive;
        naive.imbue(std::locale());
        naive << 1.2;
        EXPECT(naive.str().find(',') != std::string::npos);
    }

    const std::string scalar = appsflyer::detail::encodeJsonNumber(1.2);
    EXPECT(scalar.find('.') != std::string::npos);
    EXPECT(scalar.find(',') == std::string::npos);

    cocos2d::ValueMap nested;
    nested["lat"] = cocos2d::Value(48.8566);
    nested["lon"] = cocos2d::Value(2.3522);
    cocos2d::ValueMap map;
    map["revenue"] = cocos2d::Value(1.2);
    map["coords"] = cocos2d::Value(nested);
    const std::string json = appsflyer::detail::encodeValueMapJson(map);
    EXPECT(json.find("1.2") != std::string::npos);
    EXPECT(json.find("1,2") == std::string::npos);
    EXPECT(json.find("48.8566") != std::string::npos);
    const std::string lon = appsflyer::detail::encodeJsonNumber(2.3522);
    EXPECT(lon.find('.') != std::string::npos);
    EXPECT(lon.find(',') == std::string::npos);
    EXPECT(json.find("\"lon\":") != std::string::npos);
    EXPECT(json.find(lon) != std::string::npos);

    EXPECT(appsflyer::detail::encodeJsonInt64(1700000000000LL) == "1700000000000");
}

static void test_decode_json_object_numbers_and_nesting() {
    {
        const cocos2d::ValueMap map =
            appsflyer::detail::decodeJsonObjectToValueMap(R"({"a":42,"status":"FOUND"})");
        EXPECT(map.size() == 2);
        EXPECT(map.at("a").getType() == cocos2d::Value::Type::INTEGER);
        EXPECT(map.at("a").asInt() == 42);
        EXPECT(map.at("status").asString() == "FOUND");
    }
    {
        const cocos2d::ValueMap map = appsflyer::detail::decodeJsonObjectToValueMap(
            R"({"install_time_ms":1700000000000,"af_status":"Organic"})");
        EXPECT(map.size() == 2);
        EXPECT(map.at("install_time_ms").getType() == cocos2d::Value::Type::DOUBLE);
        EXPECT(map.at("install_time_ms").asDouble() == 1700000000000.0);
    }
    {
        const cocos2d::ValueMap map =
            appsflyer::detail::decodeJsonObjectToValueMap(R"({"n":2147483648})");
        EXPECT(map.at("n").getType() == cocos2d::Value::Type::DOUBLE);
    }
    {
        const cocos2d::ValueMap map = appsflyer::detail::decodeJsonObjectToValueMap(R"({"n":-})");
        EXPECT(map.at("n").getType() == cocos2d::Value::Type::STRING);
        EXPECT(map.at("n").asString() == "-");
    }
    {
        const cocos2d::ValueMap map =
            appsflyer::detail::decodeJsonObjectToValueMap(R"({"d":1e999})");
        EXPECT(map.at("d").getType() == cocos2d::Value::Type::STRING);
        EXPECT(map.at("d").asString() == "1e999");
    }
    {
        const cocos2d::ValueMap map = appsflyer::detail::decodeJsonObjectToValueMap(
            R"({"deepLink":{"x":1},"status":"FOUND"})");
        EXPECT(map.size() == 2);
        EXPECT(map.at("status").asString() == "FOUND");
        EXPECT(map.at("deepLink").getType() == cocos2d::Value::Type::MAP);
        EXPECT(map.at("deepLink").asValueMap().at("x").asInt() == 1);
    }
    {
        const cocos2d::ValueMap map =
            appsflyer::detail::decodeJsonObjectToValueMap(R"({"tags":["a"],"status":"FOUND"})");
        EXPECT(map.size() == 2);
        EXPECT(map.at("status").asString() == "FOUND");
        EXPECT(map.at("tags").getType() == cocos2d::Value::Type::VECTOR);
        EXPECT(map.at("tags").asValueVector().at(0).asString() == "a");
    }
    {
        const cocos2d::ValueMap map = appsflyer::detail::decodeJsonObjectToValueMap(
            R"({"a":"}","b":[1,{"c":2}],"status":"FOUND"})");
        EXPECT(map.size() == 3);
        EXPECT(map.at("status").asString() == "FOUND");
        EXPECT(map.at("b").asValueVector().size() == 2);
    }
}

static void test_start_await_response_wires_param() {
    appsflyer::detail::resetTestHooks();
    g_rpcCallOrder.clear();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::string capturedParams;
    appsflyer::detail::setRpcExecutorForTests(
        [&capturedParams](const std::string& method, const std::string& params) -> appsflyer::rpc::RpcResult {
            g_rpcCallOrder.push_back(method);
            if (method == "start") {
                capturedParams = params;
            }
            return successEnvelope();
        });

    std::atomic<bool> done{false};
    appsflyer::start(true, [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done = true;
    });
    for (int i = 0; i < 400 && !done.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load());
    EXPECT(capturedParams.find("awaitResponse") != std::string::npos);
    EXPECT(capturedParams.find("true") != std::string::npos);
}

static void test_log_ad_revenue_mediation_network_schema_value_map() {
    EXPECT(appsflyer::detail::schemaKey_MediationNetwork(appsflyer::MediationNetwork::ApplovinMax) ==
           "applovinMax");
    EXPECT(appsflyer::detail::resolveValueMap_logAdRevenue_mediationNetwork(
               appsflyer::detail::schemaKey_MediationNetwork(appsflyer::MediationNetwork::ApplovinMax)) ==
           "applovin_max");
    EXPECT(appsflyer::detail::resolveValueMap_logAdRevenue_mediationNetwork(
               appsflyer::detail::schemaKey_MediationNetwork(appsflyer::MediationNetwork::CustomMediation)) ==
           "custom_mediation");
    EXPECT(appsflyer::detail::resolveValueMap_logAdRevenue_mediationNetwork("unknown_wire") ==
           "unknown_wire");

    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::string capturedParams;
    appsflyer::detail::setRpcExecutorForTests(
        [&capturedParams](const std::string& method, const std::string& params) -> appsflyer::rpc::RpcResult {
            if (method == "logAdRevenue") {
                capturedParams = params;
            }
            return successEnvelope();
        });

    std::atomic<bool> done{false};
    appsflyer::LogAdRevenueParams revenue;
    revenue.monetizationNetwork = "qa";
    revenue.mediationNetwork = appsflyer::MediationNetwork::ApplovinMax;
    revenue.currencyIso4217Code = "USD";
    revenue.revenue = 1.5;
    appsflyer::logAdRevenue(revenue, [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done = true;
    });
    for (int i = 0; i < 400 && !done.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load());
    EXPECT(capturedParams.find("\"mediationNetwork\":\"applovin_max\"") != std::string::npos);
}

static void test_set_log_level_android_wire_transform() {
    EXPECT(appsflyer::detail::resolveTransform_androidLogLevel("debug") == "DEBUG");
    EXPECT(appsflyer::detail::resolveTransform_androidLogLevel("none") == "NONE");

    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::string capturedParams;
    appsflyer::detail::setRpcExecutorForTests(
        [&capturedParams](const std::string& method, const std::string& params) -> appsflyer::rpc::RpcResult {
            if (method == "setLogLevel") {
                capturedParams = params;
            }
            return successEnvelope();
        });

    std::atomic<bool> done{false};
    appsflyer::setLogLevel(appsflyer::LogLevel::Debug, [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done = true;
    });
    for (int i = 0; i < 400 && !done.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load());
    EXPECT(capturedParams.find("\"logLevel\":\"DEBUG\"") != std::string::npos);
}

static void test_validate_purchase_android_wire_transform() {
    EXPECT(appsflyer::detail::resolveTransform_androidPurchaseType("oneTimePurchase") == "one_time_purchase");
    EXPECT(appsflyer::detail::resolveTransform_androidPurchaseType("subscription") == "subscription");

    appsflyer::detail::resetTestHooks();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::string capturedParams;
    appsflyer::detail::setRpcExecutorForTests(
        [&capturedParams](const std::string& method, const std::string& params) -> appsflyer::rpc::RpcResult {
            if (method == "validateAndLogInAppPurchase") {
                capturedParams = params;
            }
            return successEnvelope();
        });

    std::atomic<bool> done{false};
    appsflyer::ValidateAndLogInAppPurchaseParams params;
    params.purchase.purchaseType = appsflyer::PurchaseType::OneTimePurchase;
    params.purchase.productId = "sku_qa";
    params.purchase.purchaseToken = "token_qa";
    appsflyer::validateAndLogInAppPurchase(params, [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done = true;
    });
    for (int i = 0; i < 400 && !done.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load());
    EXPECT(capturedParams.find("\"purchaseType\":\"one_time_purchase\"") != std::string::npos);
    EXPECT(capturedParams.find("\"productId\":\"sku_qa\"") != std::string::npos);
    EXPECT(capturedParams.find("\"purchaseToken\":\"token_qa\"") != std::string::npos);
}

static void test_rpc_envelope_data_unwrap() {
    appsflyer::rpc::RpcResult rpc;
    rpc.success = true;
    rpc.dataJson = R"({"success":true,"data":"af_uid_123"})";
    const AppsFlyerResult result = appsflyer::detail::toAppsFlyerResult(rpc);
    EXPECT(result.success);
    EXPECT(result.dataJson == R"("af_uid_123")");

    rpc.dataJson = R"({"success":true,"data":null})";
    const AppsFlyerResult voidResult = appsflyer::detail::toAppsFlyerResult(rpc);
    EXPECT(voidResult.success);
    EXPECT(voidResult.dataJson == "null");
}

static void test_extract_json_raw_field() {
    const std::string envelope = R"({"success":true,"data":{"ready":true}})";
    const std::string raw = appsflyer::detail::extractJsonRawField(envelope, "data");
    EXPECT(raw == R"({"ready":true})");
}

static void test_serial_worker_no_interleaved_init_wire_calls() {
    appsflyer::detail::resetTestHooks();
    g_rpcCallOrder.clear();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::mutex orderMutex;
    appsflyer::detail::setRpcExecutorForTests(
        [&orderMutex](const std::string& method, const std::string&) -> appsflyer::rpc::RpcResult {
            std::lock_guard<std::mutex> lock(orderMutex);
            g_rpcCallOrder.push_back(method);
            return successEnvelope();
        });

    std::atomic<int> done{0};
    auto bump = [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done++;
    };

    std::atomic<bool> release{false};
    std::thread racer([&] {
        while (!release.load(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
        appsflyer::isStopped(bump);
    });

    appsflyer::InitParams params;
    params.devKey = "key";
    appsflyer::init(params, bump);
    release.store(true, std::memory_order_release);
    racer.join();

    for (int i = 0; i < 800 && done.load() < 2; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load() == 2);
    EXPECT(g_rpcCallOrder.size() == 3);

    const auto info = std::find(g_rpcCallOrder.begin(), g_rpcCallOrder.end(), "setPluginInfo");
    const auto init = std::find(g_rpcCallOrder.begin(), g_rpcCallOrder.end(), "init");
    EXPECT(info != g_rpcCallOrder.end());
    EXPECT(init != g_rpcCallOrder.end());
    EXPECT(init == info + 1);
    const auto stopped = std::find(g_rpcCallOrder.begin(), g_rpcCallOrder.end(), "isStopped");
    EXPECT(stopped != g_rpcCallOrder.end());
    EXPECT(stopped == info || stopped == init + 1);
}

static void test_set_plugin_info_params_match_metadata() {
    appsflyer::detail::resetTestHooks();
    g_rpcCallOrder.clear();
    appsflyer::detail::setGameThreadPosterForTests(syncGameThread);
    std::string capturedPluginInfo;
    appsflyer::detail::setRpcExecutorForTests(
        [&capturedPluginInfo](const std::string& method, const std::string& params) -> appsflyer::rpc::RpcResult {
            g_rpcCallOrder.push_back(method);
            if (method == "setPluginInfo") {
                capturedPluginInfo = params;
            }
            return successEnvelope();
        });

    std::atomic<bool> done{false};
    appsflyer::InitParams params;
    params.devKey = "key";
    appsflyer::init(params, [&done](const AppsFlyerResult& r) {
        EXPECT(r.success);
        done = true;
    });
    for (int i = 0; i < 400 && !done.load(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT(done.load());
    const std::string pluginNeedle =
        std::string("\"plugin\":\"") + appsflyer::kAppsFlyerPluginId + "\"";
    const std::string versionNeedle = std::string("\"pluginVersion\":\"") +
                                      appsflyer::kAppsFlyerPluginVersion + "\"";
    EXPECT(capturedPluginInfo.find(pluginNeedle) != std::string::npos);
    EXPECT(capturedPluginInfo.find(versionNeedle) != std::string::npos);
}

int main() {
    test_task_completes_on_game_thread();
    test_deep_link_register_rollback_on_failure();
    test_chain_order_deep_link_before_init();
    test_serial_worker_no_interleaved_init_wire_calls();
    test_deep_link_status_normalization();
    test_set_plugin_info_params_match_metadata();
    test_decode_conversion_event_payload();
    test_unregister_deep_link_clears_cpp_handler();
    test_unregister_conversion_clears_cpp_handler();
    test_json_number_encoding_ignores_global_locale();
    test_decode_json_object_numbers_and_nesting();
    test_start_await_response_wires_param();
    test_log_ad_revenue_mediation_network_schema_value_map();
    test_set_log_level_android_wire_transform();
    test_validate_purchase_android_wire_transform();
    test_rpc_envelope_data_unwrap();
    test_extract_json_raw_field();
    std::printf("All AppsFlyer task tests passed.\n");
    return 0;
}
