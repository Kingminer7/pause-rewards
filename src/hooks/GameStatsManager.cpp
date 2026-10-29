#include <Geode/modify/GameStatsManager.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include "../Events.hpp"
#include "../Utils.hpp"

using namespace geode::prelude;
using namespace emerald;

class $modify(RewardGSM, GameStatsManager) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("GameStatsManager::storeRewardState")) {
            auto helper = PRHelper::get();
            helper->addGeneralHook(h.unwrap());
        }
    }

    void storeRewardState(GJRewardType type, int id, int remaining, std::string str) {
        GameStatsManager::storeRewardState(type, id, remaining, std::move(str));
        ChestStatusEvent().send();
    }
};