#pragma once
#include <mutex>
#include <utility>
#include <vector>


enum class EventType {
    StartGame,
    ReturnToMenu,
    QuitApp,
    MoveLeft,
    MoveRight,
    RotateLeft,
    RotateRight,
    FlipHorizontal,
    FlipVertical,
    MoveDown,
    Accept,
    TogglePause,
    Wait
};

struct Event {
    EventType type;
};

class EventQueue {
public:
    void push(Event e);
    std::vector<Event> drain();

private:
    std::mutex mtx_;
    std::vector<Event> events_;
};