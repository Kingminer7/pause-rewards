#include <Geode/modify/System.hpp>
#include "../Utils.hpp"

using namespace geode::prelude;

class $modify(HookedFMODSystem, FMOD::System) {
    static void onModify(auto& self) {
        if (auto h = self.getHook("FMOD::System::playSound")) {
            auto helper = PRHelper::get();
            helper->addPauseHook(h.unwrap());
        }
    }

    FMOD_RESULT playSound(FMOD::Sound* sound, FMOD::ChannelGroup* channelgroup, bool paused, FMOD::Channel** channel)  {
        auto helper = PRHelper::get();
        if (channelgroup == FMODAudioEngine::get()->m_globalChannel) {
            channelgroup = helper->m_fmodGroup;
            helper->m_fmodGroup->setVolume(FMODAudioEngine::get()->m_sfxVolume);
        }
        return System::playSound(sound, channelgroup, paused, channel);
    }
};

$on_mod(Loaded) {
    auto system = FMODAudioEngine::get()->m_system;
    auto helper = PRHelper::get();
    system->createChannelGroup("SFX", &helper->m_fmodGroup);
    helper->m_fmodGroup->setVolume(FMODAudioEngine::get()->m_sfxVolume);
}