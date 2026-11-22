#include "randomstrategy.h"
#include "game.h"
#include <time.h>  

RandomStrategy::RandomStrategy()
{
    lastMoveCommand = MoveCommand(rand() % 6);
}

MoveCommand RandomStrategy::GetNextMove(Game game)
{
    //Left, Right, Flip V, Flip H, Down, Discard
    MoveCommand MC = MoveCommand(rand() % 6);

    lastMoveCommand = MC;

    return MC;
}

bool RandomStrategy::ContinueToNextRound()
{
    return true;
}
