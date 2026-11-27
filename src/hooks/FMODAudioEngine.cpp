#include <Geode/modify/FMODAudioEngine.hpp>
#include "../Utils.hpp"

using namespace geode::prelude;

class $modify(RewardFMOD, FMODAudioEngine) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("FMODAudioEngine::playMusic")) {
            auto helper = PRHelper::get();
            helper->addAudioHook(h.unwrap());
        }
    }

    void playMusic(std::string path, bool shouldLoop, float fadeInTime, int channel) {}
};