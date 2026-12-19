#include "MiniShopLayer.hpp"

#include <emerald/utils/NodeSearch.hpp>

bool MiniShopLayer::init(ShopType type) {
    auto layer = GJShopLayer::create(type);
    auto btn = search::NodeSearch()
        .type<CCMenu>(0)
        .spriteFrame("GJ_arrow_03_001.png").search(layer);
    if (!PRMiniLayer::init(layer, btn)) return false;
    addBackgroundNode(layer->getChildByType<CCSprite>(0));
    return true;
}

MiniShopLayer* MiniShopLayer::create(ShopType type)  {
    auto ret = new MiniShopLayer;
    if (ret->init(type)) return ret->autorelease(), ret;
    return delete ret, nullptr;
}
