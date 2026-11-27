#include "Utils.hpp"

#include <emerald/utils/NodeQuery.hpp>

using namespace geode::prelude;
using namespace emerald;

bool PRHelper::hasChestAvailable() {
    auto gsm = GameStatsManager::get();
    if (gsm->m_rewardItems->count() == 0) {
        GameLevelManager::get()->m_GJRewardDelegate = nullptr;
        GameLevelManager::get()->getGJRewards(0);
        return false;
    }
    // theres a chance these are backwards
    auto bigChest = typeinfo_cast<GJRewardItem *>(gsm->m_rewardItems->objectForKey(1));
    auto smallChest = typeinfo_cast<GJRewardItem *>(gsm->m_rewardItems->objectForKey(2));

    return bigChest && smallChest && (bigChest->m_timeRemaining == 0 || smallChest->m_timeRemaining == 0);
    return false;
}

bool PRHelper::hasQuestAvailable() {
    for (int i = 1; i < 4; i++) {
        auto c = GameStatsManager::get()->getChallenge(i);
        if (c && c->m_canClaim) {
            return true;
        }
    }
    return false;
}

void PRHelper::toggleAudioHooks(bool toggled) {
    for (auto hook : m_audioHooks) {
        if (auto res = hook->toggle(toggled); !res) {
            log::warn("Failed to toggle {} hook - {}", hook->getDisplayName(), res.unwrapErr());
        }
    }
}

void PRHelper::toggleListenHooks(bool toggled) {
    for (auto hook : m_listenHooks) {
        if (auto res = hook->toggle(toggled); !res) {
            log::warn("Failed to toggle {} hook - {}", hook->getDisplayName(), res.unwrapErr());
        }
    }
}

void PRHelper::addAudioHook(Hook* hook) {
    m_audioHooks.push_back(hook);
    hook->setAutoEnable(false);
    if (auto res = hook->disable(); !res) {
        log::warn("Failed to disable {} hook - {}", hook->getDisplayName(), res.unwrapErr());
    }
}

void PRHelper::addListenHook(Hook* hook) {
    m_listenHooks.push_back(hook);
    hook->setAutoEnable(false);
    if (auto res = hook->disable(); !res) {
        log::warn("Failed to disable {} hook - {}", hook->getDisplayName(), res.unwrapErr());
    }
}

PRHelper* PRHelper::get() {
    static auto instance = new PRHelper;
    return instance;
}