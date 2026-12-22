#pragma once
#include "playerstrategy.h"

class HumanStrategy :public PlayerStrategy {
public:
    HumanStrategy();
    FinalMoveCommand GetNextMove(EventType event, Game game);
    bool ContinueToNextRound(EventType event);
};