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
	void SetRamp(Ramp* ramp);
	void SetRound(int rnd);

	int round;
	int failedAttemps;
	int score;
	int currentBlockCount;

	Block GetCurrentBlock() const;
	void GetBoard() const; // Zwrot boardu do odczytu

	void GetPlayedMove(); // Finalny wykonany ruch (różnica pomiędzy pozycją startową a końcową)

	bool gameOver;

	Board board;//Temp in public
private:
	Block GetRandomBlock();
	Block GetStartingBlock();
	void DiscardBlock();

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

	void CalculateScore();

	std::vector<Block> blocks;
	std::vector<Block> startingBlocks;
	Block currentBlock;
};
