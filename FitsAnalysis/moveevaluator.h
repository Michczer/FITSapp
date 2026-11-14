#pragma once
#include "moveanalysis.h"
#include "game.h"
#include <string>

class MoveEvaluator {
public:
	void SetGame(Game game);
	MoveAnalysis EvaluateMove();
	std::string BuildExplaination();
private:
	bool CreatedHoles();
	bool BlockedBonusField();
	Game game;
};