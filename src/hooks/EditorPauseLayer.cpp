#include <Geode/modify/EditorPauseLayer.hpp>
#include <emerald/make/Make.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include "../Utils.hpp"
#include "../ui/RewardsPopup.hpp"
#include "../Events.hpp"

using namespace geode::prelude;
using namespace emerald;

class $modify(RewardEditorPause, EditorPauseLayer) {
    struct Fields {
        ~Fields() {
            PRHelper::get()->toggleGeneralHooks(false);
        }
    };

    bool init(LevelEditorLayer* lel) {
        if (!EditorPauseLayer::init(lel)) return false;
        if (!Mod::get()->getSettingValue<bool>("editor")) return true;
        m_fields.self(); // just so fields exists
        auto helper = PRHelper::get();
        auto btnNode = Make<NineSlice>::create("GJ_button_05.png")
            .size(82, 26)
            .children(
                Make<Label>::create("Rewards", "bigFont.fnt")
                    .with([](auto lab) {
                        lab->setLimitLabelWidth(50.f);
                    })
                    .posAnchored(Anchor::Center, {-8, 1}),
                Make<CCSprite>::createFrameName("rewards.png"_spr)
                    .scale(.3)
                    .posAnchored(Anchor::Right, {-13.825, .5})
            )
            .layout(AnchorLayout::create());

        auto btn = CCMenuItemExt::createSpriteExtra(btnNode, [](auto){
            RewardsPopup::create()->show();
        });
        btn->setID("rewards-button"_spr);
        auto menu = getChildByID("settings-menu");
        menu->addChild(btn);
        menu->updateLayout();
        helper->toggleGeneralHooks(true);

        const auto& check = [this](bool quests, bool chests) {
            NodeQuery(this).id("settings-menu").id<CCMenuItemSpriteExtra>("rewards-button"_spr).index(0).type<CCSprite>().ifOk([quests, chests](auto node) {
                if (quests || chests) {
                    if (node->getChildByID("alert")) return;
                    if (auto alert = CCSprite::createWithSpriteFrameName("exMark_001.png")) {
                        alert->setScale(.6f);
                        alert->setID("alert");
                        alert->setPosition(CCPoint{40.f, 37.f});
                        node->addChild(alert);
                    }
                } else {
                    if (auto alert = node->getChildByID("alert")) {
                        alert->removeFromParent();
                    }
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
