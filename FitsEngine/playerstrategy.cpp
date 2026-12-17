#pragma once
#include "playerstrategy.h"
#include "game.h"
#include <iostream>

PlayerStrategy::PlayerStrategy()
{
};

MoveCommand PlayerStrategy::GetNextMove(EventType event, Game game)
{
    return MoveCommand::Wait;;
}

bool PlayerStrategy::ContinueToNextRound(EventType event)
{
    return true;
}
