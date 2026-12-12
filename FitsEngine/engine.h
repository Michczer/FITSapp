#pragma once
#include "board.h"
#include "gamestate.h"
#include "enginesnapshot.h"
#include "blocks.cpp"
#include "playerstrategy.h"
#include "eventqueue.h"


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

	bool gameOver; // TBD
	int roundCounter;
	int failedAttemps;
	int totalScore;
	int roundScore;
	int currentBlockCount;
	Board board;
	PlayerStrategy* currentStrategy;
	Block currentBlock;
	
private:
	EngineSnapshot BuildSnapshotLocked() const;
	Block GetRandomBlock();
	Block GetStartingBlock();
	std::vector<Block> GetAllBlocks();
	std::vector<Block> GetStartingBlocks();
	void StartNextRound();
	void ChangeState(GameState nextState);
	void ProcessMove(MoveCommand mc);
	void MoveBlockLeft();
	void MoveBlockRight();
	void MoveBlockDown();
	void RotateBlock();
	void RotateBlockLeft();
	void RotateBlockRight();
	bool IsBlockOutside();
	bool IsBlockInBufferZone();
	bool BlockFits();
	void LockBlock();
	void Reset();
	std::vector<Block> blocks;
	std::vector<Block> startingBlocks;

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