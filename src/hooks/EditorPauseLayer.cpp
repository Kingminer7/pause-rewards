#include <Geode/modify/EditorPauseLayer.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include "../Utils.hpp"
#include "../ui/RewardsPopup.hpp"
#include "../Events.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

class $modify(RewardEditorPause, EditorPauseLayer) {
    struct Fields {
        ~Fields() {
            PRHelper::get()->toggleListenHooks(false);
        }
    };

    bool init(LevelEditorLayer* lel) {
        if (!EditorPauseLayer::init(lel)) return false;
        if (!Mod::get()->getSettingValue<bool>("editor")) return true;
        m_fields.self(); // just so fields exists
        auto helper = PRHelper::get();

        auto menu = getChildByID("settings-menu");

        auto btnNode = Make<ButtonBackgroundSprite>::createNodeLabel(Make<CCSprite>::createFrameName("rewards.png"_spr),"Rewards", "bigFont.fnt", "GJ_button_05.png")
            .btnWidth(82)
            .btnHeight(26)
            .nodeScale(.3f)
            .padding(6.f, 4.f, 6.f, 4.f)
            .nodeAlign(ButtonBackgroundSprite::NodeAlignment::Right);

        Make<CCMenuItemSpriteExtra>::createCB(btnNode, [](auto){
            RewardsPopup::create()->show();
        }).id("rewards-button"_spr)
            .intoParent(menu)
            .updateLayout();
        helper->toggleListenHooks(true);

        const auto& check = [this](bool quests, bool chests) {
            NodeQuery(this).id("settings-menu").id<CCMenuItemSpriteExtra>("rewards-button"_spr).index(0).type<CCSprite>().ifOk([quests, chests](auto node) {
                if (quests || chests) {
                    if (node->getChildByID("alert")) return;
                    Make<CCSprite>::createFrameName("exMark_001.png")
                        .scale(.6f)
                        .id("alert")
                        .pos(40.f, 37.f)
                        .parent(node);
                } else if (auto alert = node->getChildByID("alert")) {
                    alert->removeFromParent();
                }
            });
        };
        addEventListener(QuestStatusEvent(), [helper, check] {
            check(helper->hasQuestAvailable(), helper->hasChestAvailable());
        });
        addEventListener(ChestStatusEvent(), [helper, check] {
            check(helper->hasQuestAvailable(), helper->hasChestAvailable());
        });
        check(helper->hasQuestAvailable(), helper->hasChestAvailable());
        return true;
    }
};
