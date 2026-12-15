#include "MiniTreasureRoom.hpp"

#include "MiniShopLayer.hpp"
#include "ModLayers.hpp"
#include "../Utils.hpp"
#include <emerald/utils/Intercepter.hpp>
#include <emerald/utils/NodeQuery.hpp>

using namespace emerald::prelude;

bool MiniTreasureRoom::init() {
    auto layer = SecretRewardsLayer::create(false);
    if (!PRMiniLayer::init(layer, layer->getChildByID("exit-menu")->getChildByType<CCMenuItemSpriteExtra*>(0))) return false;
    auto background = layer->getChildByID("background");
    if (auto shader = layer->getChildByID("shader-background")) {
        if (background) background->setVisible(true);
        shader->removeFromParent();
    }
    addBackgroundNode(background);

    NodeQuery(layer).id("main-contents").id("scroll-layer").id("pages").id("page5").id("store-menu").ifOk([](auto sm) {
        #define replaceShop(whose) \
            if (auto whose = typeinfo_cast<CCMenuItemSpriteExtra*>(sm->getChildByID(#whose"-shop"))) \
                Intercepter::create(whose, [](Intercepter* inter, CCObject* sender) {  \
                    MiniShopLayer::create(static_cast<ShopType>(sender->getTag()))->show(); \
                }); \
            else log::error("Could not find shop {}!", #whose);

        replaceShop(scratch);
        replaceShop(creator);
        replaceShop(mechanic);
        replaceShop(diamond);

        if (auto jam = typeinfo_cast<CCMenuItemSpriteExtra*>(sm->getChildByID("zilko.jam/jam-market-button"))) {
            Intercepter::create(jam, [](Intercepter* inter, auto) {
                auto shop = stealLayer<JamMarketLayer>([inter] { inter->original(nullptr); });
                if (!shop) return;
                auto miniJam = PRMiniLayer<JamMarketLayer>::create(shop, *NodeQuery<JamMarketLayer>(shop).type<CCMenu>().type<CCMenuItemSpriteExtra>());
                miniJam->addBackgroundNode(*NodeQuery<JamMarketLayer>(shop).type<CCSprite>(0));
                miniJam->show();
            });
        }
    });

    return true;
}

void MiniTreasureRoom::onClose(CCObject* sender) {
    if (!m_layer->m_inMainLayer) return m_layer->onBack(sender);
    PRMiniLayer::onClose(sender);
}

MiniTreasureRoom* MiniTreasureRoom::create()  {
    auto ret = new MiniTreasureRoom;
    if (ret->init()) return ret->autorelease(), ret;
    return delete ret, nullptr;
}
