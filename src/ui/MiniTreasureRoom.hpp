#pragma once

#include "PRMiniLayer.hpp"

using namespace geode::prelude;

class MiniTreasureRoom : public PRMiniLayer<SecretRewardsLayer> {
public:
    bool init() override;
    void onClose(CCObject* sender) override;
    static MiniTreasureRoom* create();
};
