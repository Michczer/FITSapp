#include "humanstrategy.h"
#include "engine.h"
 

HumanStrategy::HumanStrategy()
{
    lastMoveCommand = MoveCommand(rand() % 6);
}

MoveCommand HumanStrategy::GetNextMove(EventType event)
{
    //Left, Right, Flip V, Flip H, Down, Discard

    switch (event) {
    case EventType::Accept:
        return MoveCommand::MoveDown;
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
    case EventType::RotateRight:
        return MoveCommand::RotateCounterClockwise;
        break;
    case EventType::FlipHorizontal:
        return MoveCommand::FlipHorizontally;
        break;
    case EventType::FlipVertical:
        return MoveCommand::FlipVertically;
        break;
    case EventType::Discard:
        return MoveCommand::Discard;
        break;
    }
    return MoveCommand::Wait;
}

bool HumanStrategy::ContinueToNextRound()
{
    return true;
}
