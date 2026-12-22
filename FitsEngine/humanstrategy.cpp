#include "humanstrategy.h"
#include "game.h"
 

HumanStrategy::HumanStrategy()
{
    
}

FinalMoveCommand HumanStrategy::GetNextMove(EventType event, Game game)
{
    //Left, Right, Flip V, Flip H, Down, Discard

    int block_position = game.GetCurrentBlock().columnOffset;

    switch (event) {
    case EventType::Accept:
        //return MoveCommand::MoveDown;
        return FinalMoveCommand{ block_position, 0, false, false, false, true, 0 };
        break;
    case EventType::MoveLeft:
        //return MoveCommand::MoveLeft; 
        return FinalMoveCommand{ block_position - 1, 0, false, false, false, false, 0 };
        break;
    case EventType::MoveRight:
        //return MoveCommand::MoveRight;
        return FinalMoveCommand{ block_position + 1, 0, false, false, false, false, 0 };
        break;
    case EventType::RotateLeft:
        //return MoveCommand::RotateClockwise;
        return FinalMoveCommand{ block_position, 1, false, false, false, false, 0 };
        break;
    case EventType::RotateRight:
        //return MoveCommand::RotateCounterClockwise;
        return FinalMoveCommand{ block_position, -1, false, false, false, false, 0 };
        break;
    case EventType::FlipHorizontal:
        //return MoveCommand::FlipHorizontally;
        return FinalMoveCommand{ block_position, 0, true, false, false, false, 0 };
        break;
    case EventType::FlipVertical:
        //return MoveCommand::FlipVertically;
        return FinalMoveCommand{ block_position, 0, false, true, false, false, 0 };
        break;
    case EventType::Discard:
        //return MoveCommand::Discard;
        return FinalMoveCommand{ block_position, 0, false, false, true, false, 0 };
        break;
    }
    //return MoveCommand::Wait;
    return FinalMoveCommand{ block_position, 0, false, false, false, false, 0 };
}

bool HumanStrategy::ContinueToNextRound(EventType event)
{
    if (event == EventType::Accept) return true;
    else return false;
}