#pragma once
#include "movecommand.h"
#include "enginesnapshot.h"
#include "eventqueue.h"

class Game;

class PlayerStrategy {
public:
	PlayerStrategy();
	virtual MoveCommand GetNextMove(EventType event, Game game);
	virtual bool ContinueToNextRound(EventType event);
};