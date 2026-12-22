#pragma once
#include "playerstrategy.h"

class RandomStrategy :public PlayerStrategy {
public:
    RandomStrategy();
    FinalMoveCommand GetNextMove(EventType event, Game game);
    bool ContinueToNextRound(EventType event);
};