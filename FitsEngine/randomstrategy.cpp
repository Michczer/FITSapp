#include "randomstrategy.h"
#include "game.h"
#include <time.h>  

RandomStrategy::RandomStrategy()
{
}

MoveCommand RandomStrategy::GetNextMove(EventType event, Game game)
{
    return MoveCommand(rand() % 9);
}

bool RandomStrategy::ContinueToNextRound(EventType event)
{
    return true;
}
