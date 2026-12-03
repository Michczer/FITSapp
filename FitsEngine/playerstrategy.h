#pragma once
#include "movecommand.h"
#include "enginesnapshot.h"
#include "eventqueue.h"

class Game;

class PlayerStrategy {
public:
	PlayerStrategy();
	MoveCommand lastMoveCommand;
	virtual MoveCommand GetNextMove(EventType event);
	virtual bool ContinueToNextRound();
};