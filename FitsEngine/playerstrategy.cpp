#pragma once
#include "playerstrategy.h"
#include "engine.h"
#include <iostream>

PlayerStrategy::PlayerStrategy()
{
    MoveCommand MC = MoveCommand::MoveDown;
    lastMoveCommand = MC;
};

MoveCommand PlayerStrategy::GetNextMove(EventType event)
{
    MoveCommand MC = MoveCommand::MoveDown;
    lastMoveCommand = MC;
    return lastMoveCommand;
}

bool PlayerStrategy::ContinueToNextRound()
{
    return true;
}
;
