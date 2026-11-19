#include "randomstrategy.h"
#include "game.h"
#include <time.h>  

RandomStrategy::RandomStrategy()
{
    MoveCommand MC{ 0, 0, 0 };
    lastMoveCommand = MC;
}

MoveCommand RandomStrategy::GetNextMove(Game game)
{
    srand(time(0));
    //int moveOffset = rand() % (2 - -2 + 1) + -2;
    int moveOffset = rand() % 4;
    int rotationState = rand() % 4;
    //bool discard = (rand() % 4 == 0);
    bool discard = (game.failedAttemps > 5);

    MoveCommand MC{ moveOffset, rotationState, discard };

    lastMoveCommand = MC;
    return lastMoveCommand;
}

bool RandomStrategy::ContinueToNextRound()
{
    return true;
}
