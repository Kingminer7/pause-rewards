#include <Geode/modify/ChallengeNode.hpp>
#include "../Events.hpp"
#include "../Utils.hpp"

using namespace geode::prelude;

class $modify(ChallengeNode) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("ChallengeNode::onClaimReward")) {
            auto helper = PRHelper::get();
            helper->addGeneralHook(h.unwrap());
        }
    }

    void onClaimReward(CCObject *sender) {
        ChallengeNode::onClaimReward(sender);
        QuestStatusEvent().send();
    }
};