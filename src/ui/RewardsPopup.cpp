#include "RewardsPopup.hpp"

#include "MiniTreasureRoom.hpp"
#include "../Utils.hpp"
#include <emerald/make/Make.hpp>
#include <emerald/utils/Intercepter.hpp>
#include <emerald/utils/NodeQuery.hpp>

#include "../Events.hpp"

using namespace geode::prelude;

static CCSprite* makePathSprite() {
    auto pathId = GameStatsManager::get()->m_activePath - 29;
    if (pathId > 0 && pathId < 11) {
        auto p = GJPathSprite::create(pathId);
        p->updateState();
        return p;
    }
    return CCSprite::createWithSpriteFrameName("noPath.png"_spr);
}

bool RewardsPopup::init() {
    if (!Popup::init(250, 80)) return false;
    setID("RewardsPopup"_spr);
    PRHelper::get()->toggleAudioHooks(true);

    auto helper = PRHelper::get();

    Make<CCMenu>::create()
        .id("rewards-menu")
        .anchor(.5, .5)
        .size(260, 60)
        .children(
            Make<Button>::createFrameName("quests.png"_spr, [](auto) {
                ChallengesPage::create()->show();
            })
            .withMake([helper](auto btn) {
                btn.listen(QuestStatusEvent(), [helper, btn] {
                    if (helper->hasQuestAvailable()) {
                        if (btn->getChildByID("alert")) return;
                        Make<CCSprite>::createFrameName("exMark_001.png")
                            .scale(.625f)
                            .id("alert")
                            .pos(45.f, 46.875f)
                            .parent(btn);
                    } else if (auto alert = btn->getChildByID("alert")) {
                        alert->removeFromParent();
                    }
                });
                if (helper->hasQuestAvailable()) {
                    Make<CCSprite>::createFrameName("exMark_001.png")
                        .scale(.625f)
                        .id("alert")
                        .pos(45.f, 46.875f)
                        .parent(btn);
                }
            }).id("quests-button").scale(.8),
            Make<Button>::createFrameName("GJ_dailyRewardBtn_001.png", [](auto) {
                auto page = RewardsPage::create();
                if (auto bibutton = typeinfo_cast<CCMenuItemSpriteExtra*>(page->m_buttonMenu->getChildByID("cvolton.betterinfo/history-button"))) {
                    Intercepter::create(bibutton, [](auto, auto) {
                        FLAlertLayer::create("Sorry!", "BetterInfo's Chest History is disabled in the pause menu. Please exit the level to view this.", "Ok")->show();
                    });
                    bibutton->setOpacity(127);
                    bibutton->setColor(ccColor3B{127, 127, 127});
                }
                page->show();
            }).withMake([helper](auto btn) {
                btn.listen(ChestStatusEvent(), [btn, helper] {
                    if (helper->hasChestAvailable()) {
                        if (btn->getChildByID("alert")) return;
                        Make<CCSprite>::createFrameName("exMark_001.png")
                            .scale(.5f)
                            .id("alert")
                            .pos(CCPoint{40.f, 37.5f})
                            .parent(btn);
                    } else if (auto alert = btn->getChildByID("alert")) {
                        alert->removeFromParent();
                    }
                });
                if (helper->hasChestAvailable()) {
                    if (btn->getChildByID("alert")) return;
                    Make<CCSprite>::createFrameName("exMark_001.png")
                        .scale(.5f)
                        .id("alert")
                        .pos(CCPoint{40.f, 37.5f})
                        .parent(btn);
                }
            }).id("daily-button"),
            Make<Button>::createNode(makePathSprite(), [](auto) {
                GJPathsLayer::create()->show();
            }).id("paths-button"),
            Make<Button>::createFrameName(GameManager::get()->getUGV("5") ? "secretDoorBtn_open_001.png" : "secretDoorBtn_closed_001.png", [this](auto) {
                if (Mod::get()->getSettingValue<bool>("gambling") && random::generate(0, 100) == 42) {
                    // thanks undefined for idea
                    auto cot = SecretLayer4::create();
                    PRMiniLayer<SecretLayer4>::create(cot, *NodeQuery(cot).id("menu").id<CCMenuItemSpriteExtra>("back-button"))->show();
                    return;
                }
                int count = GameStatsManager::get()->getStat("21");
                if (GameManager::get()->getUGV("5")) {
                    auto layer = MiniTreasureRoom::create();
                    layer->show();
                } else if (count < 5) {
                    int needed = 5 - count;
                    auto dialog = DialogObject::create("The Keymaster", fmt::format("Collect <cy>{}</c> more <cg>key{}</c>,<d020>\nand I will let you pass.", needed, needed > 1 ? "s" : ""), 2, 1.0, false, ccWHITE);
                    auto dialogLayer = DialogLayer::createDialogLayer(dialog, nullptr, 2);
                    dialogLayer->setZOrder(9999);
                    dialogLayer->animateInRandomSide();
                    this->addChild(dialogLayer);
                } else {
                    auto arr = CCArray::create();

                    arr->addObject(DialogObject::create("The Keymaster", "Well, well, well.<d035>\nLook who it is.", 2, 1.0, false, ccWHITE));
                    arr->addObject(DialogObject::create("The Keymaster", "I see you have the <cg>keys</c>.<d040>\nBut what comes next?", 2, 1.0, false, ccWHITE));
                    arr->addObject(DialogObject::create("The Keymaster", "The <co>door</c> is open.<d040>\nTime to find out<d010>.<d010>.<d010>.", 2, 1.0, false, ccWHITE));
                    if (random::generate(0, 100) == 18) {
                        arr->addObject(DialogObject::create("The Keymaster", "Don't tell <cc>soggy cat</c> about this.<d040>\nI wasn't supposed to let you in here<d010>.<d010>.<d010>.", 2, 1.0, false, ccWHITE));
                    }

                    auto dialogLayer = DialogLayer::createDialogLayer(nullptr, arr, 2);
                    dialogLayer->setZOrder(9999);
                    dialogLayer->animateInRandomSide();
                    this->addChild(dialogLayer);
                    GameManager::get()->setUGV("5", true);
                }
            }).id("treasure-button")
        ).layout(RowLayout::create()->setAutoScale(false))
        .parentAtPos(m_mainLayer, Anchor::Center);
    return true;
}

void RewardsPopup::onClose(CCObject* cc_object) {
    Popup::onClose(cc_object);
    PRHelper::get()->toggleAudioHooks(false);
}

void RewardsPopup::keyDown(enumKeyCodes key, double stamp) {
    Popup::keyDown(key, stamp);
    static bool soggyIsInstalled = Loader::get()->isModLoaded("capeling.soggy-mod");
    if (!soggyIsInstalled) return;
    switch (m_sogress) {
        case 0: {
            if (key == KEY_S) {
                m_sogress++;
                break;
            }
            m_sogress = 0;
            break;
        }
        case 1: {
            if (key == KEY_O) {
                m_sogress++;
                break;
            }
            m_sogress = 0;
            break;
        }
        case 2:
        case 3: {
            if (key == KEY_G) {
                m_sogress++;
                break;
            }
            m_sogress = 0;
            break;
        }
        case 4: {
            if (key == KEY_Y) {
                CCSprite* spr;
                Make<CCSprite>::create("capeling.soggy-mod/SM_sog_001.png")
                    .store(spr)
                    .id("soggy")
                    .zOrder(1000)
                    .scaleX(.562f)
                    .parentAtPos(this, Anchor::Left, {-spr->getContentWidth() / 2 / 2, 0}, false)
                    .action(CCRotateBy::create(3, 360 * 4))
                    .action(CCMoveBy::create(3, {getContentWidth() + spr->getContentWidth() * 1.4f, 0}))
                    .action(CCSequence::create(CCDelayTime::create(3), CallFuncExt::create([spr] {
                        spr->removeFromParent();
                    }), nullptr));
            }
            m_sogress = 0;
            break;
        }
        default: {
            m_sogress = 0;
            break;
        }
    }
}

RewardsPopup* RewardsPopup::create() {
    auto ret = new RewardsPopup;
    if (!ret->init()) return delete ret, nullptr;
    return ret->autorelease(), ret;
}
