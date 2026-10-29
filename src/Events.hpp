#pragma once

#include <Geode/loader/Event.hpp>

class ChestStatusEvent : public geode::Event<ChestStatusEvent, void()> {
    public:
    using Event::Event;
};

class QuestStatusEvent : public geode::Event<QuestStatusEvent, void()> {
    public:
    using Event::Event;
};
