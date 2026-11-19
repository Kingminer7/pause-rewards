#pragma once

#include <Geode/loader/Event.hpp>

struct ChestStatusEvent : geode::Event<ChestStatusEvent, void()> {
    using Event::Event;
};

struct QuestStatusEvent : geode::Event<QuestStatusEvent, void()> {
    using Event::Event;
};
