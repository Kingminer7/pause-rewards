#include <Geode/modify/GameManager.hpp>
#include "../Utils.hpp"

using namespace geode::prelude;

class $modify(RewardGM, GameManager) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("GameManager::fadeInMusic")) {
            auto helper = PRHelper::get();
            helper->addGeneralHook(h.unwrap());
        }
    }

    void fadeInMusic(std::string p0) {}
};