#include "AfQaAutoRun.h"

#include "AfQaConfig.h"
#include "AfQaLog.h"
#include "AppsFlyer/AppsFlyerDeepLinkData.h"
#include "AppsFlyer/AppsFlyerX.h"

USING_NS_CC;

namespace afqa {

namespace {

static QaCredentials gCreds;
static constexpr char kE2eUserId[] = "e2e_user_42";

static void logTaskError(const char* tag, const AppsFlyerResult& r) {
    const char* msg = r.hasError && !r.error.message.empty() ? r.error.message.c_str() : "failed";
    AF_QA_LOG(tag, "error: %s", msg);
}

static void onConversionSuccess(ValueMap installData) {
    std::string payload;
    for (const auto& t : installData) {
        if (!payload.empty()) {
            payload += ", ";
        }
        payload += t.first + "=" + t.second.asString();
    }
    if (installData.count("is_first_launch")) {
        payload = "is_first_launch=" + installData.at("is_first_launch").asString() + ", " + payload;
    }
    logCallback("onInstallConversionData", ("received: {" + payload + "}").c_str());
}

static void onConversionFail(ValueMap /*map*/) {
    logCallback("onInstallConversionData", "error: failure");
}

static void onDeepLink(appsflyer::DeepLinkData result) {
    const std::string status = appsflyer::deepLinkStatusToWire(result.status);
    const std::string dlv = result.deepLinkStringField("deep_link_value");
    logCallback("onDeepLinking",
                ("received: status=" + status + ", deep_link_value=" + dlv).c_str());
}

static void finishAutoRunComplete() {
    AF_QA_LOG("AUTO_APIS", "--- Auto run complete ---");
}

static void scheduleAutoRunComplete() {
    auto* director = Director::getInstance();
    director->getScheduler()->schedule(
        [](float /*dt*/) { finishAutoRunComplete(); }, director, 0.f, 0, 1.5f, false,
        "afqa_autorun_complete");
}

static void runStopCycle() {
    AppsFlyerX::stop(true).whenComplete([](const AppsFlyerResult& rStop) {
        if (!rStop.success) {
            logTaskError("stop", rStop);
        }
        AF_QA_LOG("stop", "result: true");

        AppsFlyerX::LogEventParams suppressed;
        suppressed.eventName = "qa_suppressed";
        ValueMap suppressedVals;
        suppressedVals["note"] = "must_not_http_200_while_stopped";
        suppressed.eventValues = suppressedVals;
        suppressed.awaitResponse = false;
        AppsFlyerX::logEvent(suppressed).whenComplete([](const AppsFlyerResult& rSup) {
            if (rSup.success) {
                AF_QA_LOG("logEvent", "name=qa_suppressed (unexpected success while stopped)");
            }

            AppsFlyerX::stop(false).whenComplete([](const AppsFlyerResult& rResume) {
                if (!rResume.success) {
                    logTaskError("stop", rResume);
                }
                AF_QA_LOG("stop", "result: false");

                AppsFlyerX::LogEventParams resumed;
                resumed.eventName = "qa_resumed";
                ValueMap resumedVals;
                resumedVals["note"] = "after_stop_false";
                resumed.eventValues = resumedVals;
                resumed.awaitResponse = true;
                AppsFlyerX::logEvent(resumed).whenComplete([](const AppsFlyerResult& rResumed) {
                    if (rResumed.success) {
                        AF_QA_LOG("logEvent", "name=qa_resumed result: SUCCESS");
                    } else {
                        logTaskError("logEvent", rResumed);
                    }
                    scheduleAutoRunComplete();
                });
            });
        });
    });
}

static void runIdentityEvent() {
    AppsFlyerX::LogEventParams identity;
    identity.eventName = "qa_identity_check";
    ValueMap identityVals;
    identityVals["customer_user_id"] = kE2eUserId;
    identityVals["tenant"] = "e2e_tenant";
    identityVals["check"] = "identity_round_trip";
    identity.eventValues = identityVals;
    identity.awaitResponse = true;
    AppsFlyerX::logEvent(identity).whenComplete([](const AppsFlyerResult& r) {
        if (r.success) {
            AF_QA_LOG("logEvent",
                      "name=qa_identity_check payload={\"customer_user_id\":\"e2e_user_42\","
                      "\"tenant\":\"e2e_tenant\",\"check\":\"identity_round_trip\"}");
            AF_QA_LOG("event_payload", "customer_user_id=e2e_user_42");
        } else {
            AF_QA_LOG("logEvent", "error: qa_identity_check %s",
                      r.hasError ? r.error.message.c_str() : "failed");
        }
        runStopCycle();
    });
}

static void logStandardEventChain() {
    AppsFlyerX::LogEventParams launch;
    launch.eventName = "qa_demo_launch";
    launch.eventValues = ValueMap{};
    launch.awaitResponse = true;
    AppsFlyerX::logEvent(launch).whenComplete([](const AppsFlyerResult& rLaunch) {
        if (rLaunch.success) {
            AF_QA_LOG("logEvent(qa_demo_launch)", "result: SUCCESS");
        } else {
            AF_QA_LOG("logEvent", "error: qa_demo_launch %s",
                      rLaunch.hasError ? rLaunch.error.message.c_str() : "failed");
        }

        AppsFlyerX::LogEventParams purchase;
        purchase.eventName = "af_purchase";
        ValueMap purchaseVals;
        purchaseVals["af_revenue"] = "12.34";
        purchaseVals["af_currency"] = "USD";
        purchaseVals["af_content_id"] = "qa_sku_1";
        purchase.eventValues = purchaseVals;
        purchase.awaitResponse = true;
        AppsFlyerX::logEvent(purchase).whenComplete([](const AppsFlyerResult& rPurchase) {
            if (rPurchase.success) {
                AF_QA_LOG("logEvent: af_purchase sent", "result: SUCCESS");
            } else {
                AF_QA_LOG("logEvent", "error: af_purchase %s",
                          rPurchase.hasError ? rPurchase.error.message.c_str() : "failed");
            }

            AppsFlyerX::LogEventParams content;
            content.eventName = "af_content_view";
            ValueMap contentVals;
            contentVals["af_content_type"] = "qa";
            contentVals["af_content_id"] = "home";
            content.eventValues = contentVals;
            content.awaitResponse = true;
            AppsFlyerX::logEvent(content).whenComplete([](const AppsFlyerResult& rContent) {
                if (rContent.success) {
                    AF_QA_LOG("logEvent: af_content_view sent", "result: SUCCESS");
                } else {
                    AF_QA_LOG("logEvent", "error: af_content_view %s",
                              rContent.hasError ? rContent.error.message.c_str() : "failed");
                }

                AppsFlyerX::LogEventParams custom;
                custom.eventName = "qa_custom_purchase";
                ValueMap customVals;
                customVals["af_revenue"] = "9.99";
                customVals["af_currency"] = "USD";
                ValueMap meta;
                meta["tier"] = "gold";
                meta["seats"] = 2;
                customVals["metadata"] = meta;
                custom.eventValues = customVals;
                custom.awaitResponse = true;
                AppsFlyerX::logEvent(custom).whenComplete([](const AppsFlyerResult& rCustom) {
                    if (rCustom.success) {
                        AF_QA_LOG(
                            "logEvent",
                            "name=qa_custom_purchase payload={\"af_revenue\":\"9.99\",\"af_currency\":"
                            "\"USD\",\"metadata\":{\"tier\":\"gold\",\"seats\":2}}");
                    } else {
                        AF_QA_LOG("logEvent", "error: qa_custom_purchase %s",
                                  rCustom.hasError ? rCustom.error.message.c_str() : "failed");
                    }
                    runIdentityEvent();
                });
            });
        });
    });
}

static void runPostStartApis() {
    AppsFlyerX::getSdkVersion().whenComplete([](const AppsFlyerResult& rVer) {
        if (rVer.success) {
            AF_QA_LOG("getSDKVersion", "result: %s",
                      rVer.dataJson.empty() ? "OK" : rVer.dataJson.c_str());
        } else {
            logTaskError("getSDKVersion", rVer);
        }
        AppsFlyerX::fetchAppsFlyerUID().whenComplete([](const AppsFlyerResult& rUid) {
            if (rUid.success) {
                AF_QA_LOG("getAppsFlyerUID", "result: %s",
                          rUid.dataJson.empty() ? "OK" : rUid.dataJson.c_str());
            } else {
                logTaskError("getAppsFlyerUID", rUid);
            }
            AF_QA_LOG("AUTO_APIS", "--- Post-start auto APIs complete ---");
            logStandardEventChain();
        });
    });
}

static void onSessionReadyStart() {
    AppsFlyerX::start(true).whenComplete([](const AppsFlyerResult& r) {
        if (r.success) {
            AF_QA_LOG("start", "result: SUCCESS");
        } else {
            logTaskError("start", r);
            return;
        }
        runPostStartApis();
    });
}

static void afterInit(const AppsFlyerResult& rInit) {
    if (!rInit.success) {
        logTaskError("init", rInit);
        return;
    }
    AppsFlyerX::registerSessionReadyListener(onSessionReadyStart);
}

static void runPreStartThenInit() {
    AppsFlyerX::enableDebug(true).whenComplete([](const AppsFlyerResult& rDbg) {
        if (!rDbg.success) {
            logTaskError("enableDebug", rDbg);
        }

        AppsFlyerX::setCustomerUserId(kE2eUserId).whenComplete([](const AppsFlyerResult& rCuid) {
            if (!rCuid.success) {
                logTaskError("setCustomerUserId", rCuid);
            }
            AF_QA_LOG("setCustomerUserId", "result: %s", kE2eUserId);

            AppsFlyerX::setCurrencyCode("EUR").whenComplete([](const AppsFlyerResult& rCur) {
                if (!rCur.success) {
                    logTaskError("setCurrencyCode", rCur);
                }
                AF_QA_LOG("setCurrencyCode", "result: EUR");

                ValueMap additional;
                additional["tenant"] = "e2e_tenant";
                additional["e2e_flag"] = "1";
                AppsFlyerX::setAdditionalData(additional).whenComplete([](const AppsFlyerResult& rAdd) {
                    if (!rAdd.success) {
                        logTaskError("setAdditionalData", rAdd);
                    }
                    AF_QA_LOG("setAdditionalData",
                              "keys: tenant,e2e_flag payload={\"tenant\":\"e2e_tenant\","
                              "\"e2e_flag\":\"1\"}");
                    AF_QA_LOG("AUTO_APIS", "--- Pre-start auto APIs complete ---");

                    AppsFlyerX::InitParams params;
                    params.devKey = gCreds.devKey;
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
                    params.appId = gCreds.appId;
#endif
                    AppsFlyerX::init(params).whenComplete(afterInit);
                });
            });
        });
    });
}

} // namespace

void startQaSdkFlow() {
    gCreds = loadCredentials();
    if (!gCreds.loaded) {
        return;
    }
    resetQaLogFile();

    AppsFlyerX::registerDeepLinkListener(onDeepLink).whenComplete([](const AppsFlyerResult& rDl) {
        if (!rDl.success) {
            logTaskError("registerDeepLinkListener", rDl);
            return;
        }
        AppsFlyerX::registerConversionListener(onConversionSuccess, onConversionFail)
            .whenComplete([](const AppsFlyerResult& rConv) {
                if (!rConv.success) {
                    logTaskError("registerConversionListener", rConv);
                    return;
                }
                runPreStartThenInit();
            });
    });
}

} // namespace afqa