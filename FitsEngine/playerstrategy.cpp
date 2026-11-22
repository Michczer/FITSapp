#pragma once
#include "playerstrategy.h"
#include "game.h"
#include <iostream>

PlayerStrategy::PlayerStrategy()
{
    MoveCommand MC{ 0, 0, 0};
    lastMoveCommand = MC;
};

MoveCommand PlayerStrategy::GetNextMove(Game game)
{

    MoveCommand MC{ 3, 2, 1 };

    lastMoveCommand = MC;
    return lastMoveCommand;
}
int PlayerStrategy::TestGetNextMove(Game game)
{
    return 0;
}
bool PlayerStrategy::ContinueToNextRound()
{
    return true;
}
;
