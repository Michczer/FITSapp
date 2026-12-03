#pragma once
#include "playerstrategy.h"

class RandomStrategy :public PlayerStrategy {
public:
    RandomStrategy();
    MoveCommand GetNextMove(EventType event);
    bool ContinueToNextRound();
};