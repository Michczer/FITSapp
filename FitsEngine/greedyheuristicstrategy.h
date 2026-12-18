#pragma once
#include "playerstrategy.h"

class GreedyHeuristicStrategy :public PlayerStrategy {
public:
    GreedyHeuristicStrategy();
    FinalMoveCommand GetNextMoveTest(EventType event, Game game);
    bool ContinueToNextRound(EventType event);

private:
    double Evaluate(Game after, int score_before);
};