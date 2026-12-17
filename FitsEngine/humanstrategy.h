#pragma once
#include "playerstrategy.h"

class HumanStrategy :public PlayerStrategy {
public:
    HumanStrategy();
    MoveCommand GetNextMove(EventType event, Game game);
    bool ContinueToNextRound(EventType event);
};