#pragma once
#include "playerstrategy.h"

class RandomStrategy :public PlayerStrategy {
public:
    RandomStrategy();
    MoveCommand GetNextMove(Game game);
    bool ContinueToNextRound();
};