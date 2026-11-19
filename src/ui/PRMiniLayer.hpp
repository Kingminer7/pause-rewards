#pragma once

#include <emerald/Prelude.hpp>
#include <emerald/nodes/MiniLayer.hpp>

using namespace emerald::prelude;

template <class T = cocos2d::CCLayer>
class PRMiniLayer : public MiniLayer<T> {
protected:
    bool init(T* layer, CCMenuItemSpriteExtra* closeBtn) override {
        if (!MiniLayer<T>::init(layer, closeBtn)) return false;
        this->setID(fmt::format("Mini{}"_spr, geode::cocos::getObjectName(layer)));
        if (auto geodify = layer->getChildByID("omgrod.geodify/swelvy-background")) {
            addBackgroundNode(geodify);
        }
        return true;
    }

    std::vector<cocos2d::CCNode*> m_backgrounds;
    bool m_hiddenBg = false;
public:
    static PRMiniLayer* create(T* layer, CCMenuItemSpriteExtra* closeBtn) {
        auto ret = new PRMiniLayer;
        if (ret->init(layer, closeBtn)) return ret->autorelease(), ret;
        return delete ret, nullptr;
    }

    void onClose(cocos2d::CCObject* sender) override {
        if (this->m_closing) return;
        MiniLayer<T>::onClose(sender);
        if (m_hiddenBg) this->runAction(cocos2d::CCFadeTo::create(0.3, 0));
    }

    void show() override {
        if (this->m_noElasticity) return MiniLayer<T>::show();
        this->setOpacity(0);
        if (!m_backgrounds.empty() && geode::Mod::get()->getSettingValue<bool>("transparent")) {
            for (auto bg : m_backgrounds) bg->setVisible(false);
            m_hiddenBg = true;
            this->runAction(cocos2d::CCFadeTo::create(0.5, 150));
        }
        MiniLayer<T>::show();
    }


    void addBackgroundNode(cocos2d::CCNode* node) {
        m_backgrounds.push_back(node);
    }

    std::vector<cocos2d::CCNode*> getBackgroundNodes() {
        return m_backgrounds;
    }
};

