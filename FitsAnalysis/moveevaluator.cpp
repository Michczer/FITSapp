#include "moveevaluator.h"

void MoveEvaluator::SetGame(Game game)
{
	this->game = game;
}

MoveAnalysis MoveEvaluator::EvaluateMove()
{
	return MoveAnalysis();
}

bool MoveEvaluator::CreatedHoles()
{
	return false;
}

bool MoveEvaluator::BlockedBonusField()
{
	return false;
}
