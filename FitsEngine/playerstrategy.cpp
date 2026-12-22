#pragma once
#include "playerstrategy.h"
#include "game.h"
#include <iostream>

PlayerStrategy::PlayerStrategy()
{
};

FinalMoveCommand PlayerStrategy::GetNextMove(EventType event, Game game)
{
    return FinalMoveCommand{ 0, 0, false, false, false, false, 0 };
}

bool PlayerStrategy::ContinueToNextRound(EventType event)
{
    return true;
}
