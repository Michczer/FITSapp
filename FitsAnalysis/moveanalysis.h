#pragma once
#include "movecommand.h"
#include <string>

struct MoveAnalysis {
	MoveCommand playedMove;
	MoveCommand bestMove;
	int quality;
	int scoreDifference;
	std::string explaination;
};