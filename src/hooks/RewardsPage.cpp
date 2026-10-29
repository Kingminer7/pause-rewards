#include <Geode/modify/RewardsPage.hpp>
#include "../Utils.hpp"
#include "../Events.hpp"

using namespace geode::prelude;

class $modify(RewardsPage) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("RewardsPage::rewardsStatusFinished")) {
            auto helper = PRHelper::get();
            helper->addGeneralHook(h.unwrap());
        }
    }

    void rewardsStatusFinished(int id) {
        RewardsPage::rewardsStatusFinished(id);
        ChestStatusEvent().send();
    }
};