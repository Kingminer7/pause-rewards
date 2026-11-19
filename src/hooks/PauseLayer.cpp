#include <Geode/modify/PauseLayer.hpp>
#include <emerald/Prelude.hpp>
#include <emerald/utils/NodeQuery.hpp>
#include <emerald/make/Make.hpp>
#include "../Utils.hpp"
#include "../ui/RewardsPopup.hpp"
#include "../Events.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

class $modify(RewardPause, PauseLayer) {
    struct Fields {
        ~Fields() {
            PRHelper::get()->togglePauseHooks(false);
            PRHelper::get()->toggleGeneralHooks(false);
        }
    };

    void customSetup() {
        PauseLayer::customSetup();
        auto van = NodeQuery(this).id("main-layer").id("left-button-menu").id("quests-button").ifOk([](auto node) {
            if (Mod::get()->getSettingValue<bool>("hide-quests")) {
                node->getParent()->updateLayout();
                node->setVisible(false);
            }
        });
        if (!van && Mod::get()->getSettingValue<bool>("only-if-quests")) return;
        const auto& loc = Mod::get()->getSettingValue<std::string>("pause");
        if (loc == "Disabled") return;

        m_fields.self(); // just so fields exists
        auto helper = PRHelper::get();
        auto menu = getChildByID("main-layer")->getChildByID(loc == "Left" ? "left-button-menu" : "right-button-menu");
        Make<CCMenuItemSpriteExtra>::createCB(Make<CircleButtonSprite>::createFrameName("rewards.png"_spr, .85f, CircleBaseColor::Green, CircleBaseSize::Small).scale(.7f), [](auto){
            RewardsPopup::create()->show();
        }).id("rewards-button"_spr)
            .intoParent(menu)
            .updateLayout();

        helper->togglePauseHooks(true);
        helper->toggleGeneralHooks(true);
        helper->m_fmodGroup->setVolume(FMODAudioEngine::get()->m_sfxVolume);

        const auto& check = [this](bool quests, bool chests) {
            NodeQuery(this).id("main-layer").idRec<CCMenuItemSpriteExtra>("rewards-button"_spr).type<CircleButtonSprite>().ifOk([quests, chests](auto node) {
                if (quests || chests) {
                    if (node->getTopNode()->getChildByID("alert")) return;
                    Make<CCSprite>::createFrameName("exMark_001.png")
                        .scale(.6f)
                        .id("alert")
                        .pos(40.f, 37.f)
                        .parent(node->getTopNode());
                } else if (auto alert = node->getTopNode()->getChildByID("alert")) {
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
    }

    void onQuit(CCObject* sender) {
        PRHelper::get()->togglePauseHooks(false);
        PRHelper::get()->toggleGeneralHooks(false);
        PauseLayer::onQuit(sender);
    }

    void sfxSliderChanged(CCObject* sender) {
        PauseLayer::sfxSliderChanged(sender);
        PRHelper::get()->m_fmodGroup->setVolume(FMODAudioEngine::get()->m_sfxVolume);
    }
};
