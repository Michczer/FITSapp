#pragma once
#include "playerstrategy.h"

class HumanStrategy :public PlayerStrategy {
public:
    HumanStrategy();
    MoveCommand GetNextMove(EventType event);
    bool ContinueToNextRound();
};