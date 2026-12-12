#pragma once
#include "board.h"
#include "blocks.cpp"
#include "movecommand.h"
#include <vector>

class Game
{
public:
	Game();
	~Game();

	void ProcessMove(MoveCommand mc);
	void Reset();
	void SetRamp();

	int round;
	int failedAttemps;
	int score;
	int currentBlockCount;

private:
	Block GetRandomBlock();
	Block GetStartingBlock();

	std::vector<Block> GetAllBlocks();
	std::vector<Block> GetStartingBlocks();

	void MoveBlockLeft();
	void MoveBlockRight();
	void MoveBlockDown();
	void RotateBlockLeft();
	void RotateBlockRight();
	void FlipBlockHorizontally();
	void FlipBlockVertically();

	bool IsBlockOutside();
	bool IsBlockInBufferZone();
	bool BlockFits();
	void LockBlock();

	Board board;
	std::vector<Block> blocks;
	std::vector<Block> startingBlocks;
	Block currentBlock;

};
