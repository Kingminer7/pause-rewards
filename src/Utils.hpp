#pragma once

class PRHelper {
protected:
    PRHelper() = default;

    std::vector<geode::Hook*> m_pauseHooks{};
    std::vector<geode::Hook*> m_generalHooks{};
public:

    bool hasChestAvailable();
    bool hasQuestAvailable();

    FMOD::ChannelGroup* m_fmodGroup = nullptr;

    void togglePauseHooks(bool enabled);
    void toggleGeneralHooks(bool enabled);
    void addPauseHook(geode::Hook* hook);
    void addGeneralHook(geode::Hook* hook);

    static PRHelper* get();
};

// Based on code from Geode in Pause Menu
// https://github.com/hiimjasmine00/GeodeInPauseMenu/blob/master/src/GeodeInPauseMenu.cpp#L12-L37
template <class InpT = cocos2d::CCLayer*, class T = std::remove_pointer_t<InpT>>
geode::Ref<T> stealLayer(geode::Function<void()> func, bool music = false) {
    auto ccd = cocos2d::CCDirector::get();
    auto will = ccd->getDontCallWillSwitch();
    geode::Ref scene = ccd->getRunningScene();

    ccd->setDontCallWillSwitch(true);

    func();
    geode::Ref<T> stolen = nullptr;
    if (auto tr = geode::cast::typeinfo_cast<cocos2d::CCTransitionScene*>(ccd->getNextScene())) {
        if (tr->m_pInScene != nullptr) {
            stolen = tr->m_pInScene->getChildByType<T>(0);
        }
    }

    ccd->setDontCallWillSwitch(true);
    ccd->replaceScene(scene);
    ccd->setDontCallWillSwitch(will);
    ccd->m_pNextScene = nullptr;

    if (!stolen) return nullptr;
    stolen->removeFromParentAndCleanup(false);
    return std::move(stolen);
}