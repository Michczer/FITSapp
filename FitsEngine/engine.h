#pragma once
#include "gamestate.h"
#include "enginesnapshot.h"
#include "playerstrategy.h"
#include "eventqueue.h"
#include "game.h"

#include <mutex>
#include <vector>

class Engine {
public:
	Engine();
	void SetStrategy(PlayerStrategy* strategy);
	void Update();
	void StartNewGame();
	void DebugPrint();
	void SetPaused(bool pause);
	void TogglePaused();
	void ApplyEvents(std::vector<Event> events);
	EngineSnapshot GetSnapshot() const;

	int roundCounter;
	int totalScore;
	int roundScore;
	int roundScores[4];

	PlayerStrategy* currentStrategy;
	Game game;
	
private:
	EngineSnapshot BuildSnapshotLocked() const;

	void StartNextRound();
	void ChangeState(GameState nextState);
	

	RoundOneRamp r1;
	RoundTwoRamp r2;
	RoundThreeRamp r3;
	RoundFourRamp r4;

	std::vector<Ramp*> ramps;
	GameState currentState;

	std::vector<Event> currentInputEvents;

	bool isPaused;

	mutable std::mutex stateMtx_;

};