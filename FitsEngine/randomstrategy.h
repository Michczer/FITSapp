#pragma once
#include "playerstrategy.h"

class RandomStrategy :public PlayerStrategy {
public:
    RandomStrategy();
    MoveCommand GetNextMove(Game game);
    int TestGetNextMove(Game game);
    bool ContinueToNextRound();
};