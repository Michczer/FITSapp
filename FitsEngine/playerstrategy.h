#pragma once
#include "movecommand.h"

class Game;

class PlayerStrategy {
public:
	PlayerStrategy();
	MoveCommand lastMoveCommand;
	virtual MoveCommand GetNextMove(Game game);
	virtual bool ContinueToNextRound();
};