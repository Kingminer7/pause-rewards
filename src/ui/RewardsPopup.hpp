#pragma once

#include <Geode/ui/Popup.hpp>

class RewardsPopup : public geode::Popup {
protected:
	void keyDown(cocos2d::enumKeyCodes key, double timestamp) override;
	size_t m_sogress = 0;
public:
	bool init() override;
	void onClose(CCObject*) override;
	static RewardsPopup* create();
};
