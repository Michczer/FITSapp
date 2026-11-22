#pragma once
#include "board.h"
#include "blocks.cpp"
#include "gamestate.cpp"
#include "playerstrategy.h"

class Game {
public:
	Game();
	Block GetRandomBlock();
	Block GetStartingBlock();
	std::vector<Block> GetAllBlocks();
	std::vector<Block> GetStartingBlocks();
	void ChangeStrategy(PlayerStrategy* strategy);
	void ChangeState(GameState nextState);
	void Update();
	void StartNewGame();
	void StartNextRound();
	int blocksLeft();
	Board board;
	bool gameOver; // TBD
	int roundCounter;
	int failedAttemps;
	int totalScore;
	PlayerStrategy* currentStrategy;
	Block currentBlock;
	
private:
	void ProcessMove();
	void TestProcessMove(int move);
	void MoveBlockLeft();
	void MoveBlockRight();
	void MoveBlockDown();
	void RotateBlock();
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

};