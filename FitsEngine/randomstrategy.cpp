#include "randomstrategy.h"
#include "engine.h"
#include <time.h>  

RandomStrategy::RandomStrategy()
{
    lastMoveCommand = MoveCommand(rand() % 6);
}

MoveCommand RandomStrategy::GetNextMove(EventType event)
{
    //Left, Right, Flip V, Flip H, Down, Discard
    MoveCommand MC = MoveCommand(rand() % 9);

    lastMoveCommand = MC;

    return MC;
}

bool RandomStrategy::ContinueToNextRound()
{
    return true;
}
