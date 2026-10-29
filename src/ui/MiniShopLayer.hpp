#pragma once

#include "PRMiniLayer.hpp"
#include <Geode/binding/GJShopLayer.hpp>

using namespace geode::prelude;

class MiniShopLayer : public PRMiniLayer<GJShopLayer> {
public:
    bool init(ShopType type);

    static MiniShopLayer* create(ShopType type);
};