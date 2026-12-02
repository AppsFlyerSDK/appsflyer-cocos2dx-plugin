#include "AppDelegate.h"
#include "AfQa/AfQaAutoRun.h"
#include "HelloWorldScene.h"

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#elif USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

#include "AppsFlyer/AppsFlyerRpc.h"
#include "AppsFlyer/AppsFlyerX.h"

USING_NS_CC;

static cocos2d::Size designResolutionSize = cocos2d::Size(390, 844);

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {
#if USE_AUDIO_ENGINE
    AudioEngine::end();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::end();
#endif
}

void AppDelegate::initGLContextAttrs() {
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8};
    GLView::setGLContextAttrs(glContextAttrs);
}

static int register_all_packages() {
    return 0;
}

bool AppDelegate::applicationDidFinishLaunching() {
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    if (!glview) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || (CC_TARGET_PLATFORM == CC_PLATFORM_MAC) || \
    (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
        glview = GLViewImpl::createWithRect("AppsFlyerCocos2dX",
                                            cocos2d::Rect(0, 0, designResolutionSize.width,
                                                          designResolutionSize.height));
#else
        glview = GLViewImpl::create("AppsFlyerCocos2dX");
#endif
        director->setOpenGLView(glview);
    }

    director->setDisplayStats(true);
    director->setAnimationInterval(1.0f / 60);

    const auto frameSize = glview->getFrameSize();
    const float designAspect = designResolutionSize.width / designResolutionSize.height;
    const float frameAspect = frameSize.width / frameSize.height;
    const auto policy = (frameAspect > designAspect) ? ResolutionPolicy::FIXED_HEIGHT
                                                     : ResolutionPolicy::FIXED_WIDTH;
    glview->setDesignResolutionSize(designResolutionSize.width, designResolutionSize.height,
                                    policy);

    register_all_packages();
    auto scene = HelloWorld::createScene();
    director->runWithScene(scene);

    afqa::startQaSdkFlow();

    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    AppsFlyerX::onPause();
#endif

#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
    SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();

#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    appsflyer::detail::flushDeferredGameThreadWork();
#endif

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
    SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}