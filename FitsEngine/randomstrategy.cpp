#include "randomstrategy.h"
#include "game.h"
#include <time.h>  

RandomStrategy::RandomStrategy()
{
}

FinalMoveCommand RandomStrategy::GetNextMove(EventType event, Game game)
{
    return FinalMoveCommand{ 0, 0, false, false, false, false, 0 };
}

bool RandomStrategy::ContinueToNextRound(EventType event)
{
    return true;
}
