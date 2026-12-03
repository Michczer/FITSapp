#include "humanstrategy.h"
#include "game.h"
 

HumanStrategy::HumanStrategy()
{
    lastMoveCommand = MoveCommand(rand() % 6);
}

MoveCommand HumanStrategy::GetNextMove(EventType event)
{
    //Left, Right, Flip V, Flip H, Down, Discard

    switch (event) {
    case EventType::Accept:
        return MoveCommand::Discard;
        break;
    case EventType::MoveLeft:
        return MoveCommand::MoveLeft;
        break;
    case EventType::MoveRight:
        return MoveCommand::MoveRight;
        break;
    case EventType::RotateLeft:
        return MoveCommand::RotateClockwise;
        break;
    case EventType::FlipHorizontal:
        return MoveCommand::FlipHorizontally;
        break;
    case EventType::MoveDown:
        return MoveCommand::MoveDown;
        break;
    }
    return MoveCommand::Wait;
}

bool HumanStrategy::ContinueToNextRound()
{
    return true;
}
