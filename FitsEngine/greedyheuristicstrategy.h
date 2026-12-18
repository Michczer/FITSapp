#pragma once
#include "playerstrategy.h"

class GreedyHeuristicStrategy :public PlayerStrategy {
public:
    GreedyHeuristicStrategy();
    MoveCommand GetNextMove(EventType event, Game game);
    bool ContinueToNextRound(EventType event);

private:
    double Evaluate(Game after, int score_before);
};