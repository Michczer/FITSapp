#include "engine.h"
#include <iostream>

Engine::Engine()
{
	board = Board();
	blocks = GetAllBlocks();
	startingBlocks = GetStartingBlocks();
	currentBlock = GetStartingBlock();
	currentState = GameState::Playing;
	roundCounter = 0;
	failedAttemps = 0;
	totalScore = 0;
	roundScore = 0;
	currentBlockCount = 0;

	r1 = RoundOneRamp();
	r2 = RoundTwoRamp();
	r3 = RoundThreeRamp();
	r4 = RoundFourRamp();
	ramps = { &r1, &r2, &r3, &r4 };

	board.InsertRamp(ramps[roundCounter]);
}


Block Engine::GetRandomBlock()
{
	int randomIndex = rand() % blocks.size();
	Block block = blocks[randomIndex];
	blocks.erase(blocks.begin() + randomIndex);
	return block;
}

Block Engine::GetStartingBlock()
{
	int randomIndex = rand() % startingBlocks.size();
	Block startingBlock = startingBlocks[randomIndex];

	return startingBlock;
}

std::vector<Block> Engine::GetAllBlocks()
{
	return { Block1(), Block2(), Block3(), Block4(), Block5(), Block6(), Block7(), Block8(), Block9(), Block10(), Block11(), Block12(), Block13(), Block14(), Block15(), Block16() };
}

std::vector<Block> Engine::GetStartingBlocks()
{
	return { Block1(), Block10(), Block13(), Block16() };
}

void Engine::SetStrategy(PlayerStrategy* strategy)
{
	currentStrategy = strategy;
}

void Engine::ChangeState(GameState nextState)
{
	currentState = nextState;

	switch (currentState) {
	case GameState::Transition:
		totalScore += board.CalculateScore();
		StartNextRound();
		break;
	case GameState::MainMenu:
		break;
	case GameState::GameOver:
		roundCounter = 0;
		ChangeState(GameState::Playing);
		gameOver = true;
		break;
	case GameState::Paused:
		break;
	case GameState::Playing:
		break;
	}
}

void Engine::Update()
{
	//std::lock_guard<std::mutex> lock(stateMtx_);

	if (!currentStrategy) return;
	if (isPaused) return;

	switch (currentState) {
	case GameState::MainMenu:
		break;
	case GameState::GameOver:
		break;
	case GameState::Paused:
		break;
	case GameState::Playing:
		currentBlockCount = blocks.size();

		MoveCommand nextMove = MoveCommand::Wait;

		if (!currentInputEvents.empty()) {
			nextMove = currentStrategy->GetNextMove(currentInputEvents.front().type);
			
		}
		else {
			nextMove = currentStrategy->GetNextMove(EventType::Wait);
		}

		ProcessMove(nextMove);


		roundScore = board.CalculateScore();

		if (nextMove == MoveCommand::Discard) {
			if (blocks.size() == 0) {
				ChangeState(GameState::Transition);
				break;
			}
			currentBlock = GetRandomBlock();
			break;
		}
		break;
	}

}

void Engine::StartNewGame()
{
	Reset();
	currentBlock = GetStartingBlock();
	roundCounter = 0;
	totalScore = 0;
	failedAttemps = 0;
	board.InsertRamp(ramps[roundCounter]);
	ChangeState(GameState::Playing);
}

void Engine::StartNextRound()
{
	roundCounter += 1;

	if (roundCounter > 3)
	{
		//ChangeState(GameState::GameOver);
		StartNewGame();
	}
	else if (currentStrategy->ContinueToNextRound())
	{
		Reset();
		board.InsertRamp(ramps[roundCounter]);
		ChangeState(GameState::Playing);
	}
}

void Engine::DebugPrint()
{
	system("cls");
	std::cout << "--[BOARD]--" << std::endl;
	board.Print();
	std::cout << "CURRENT ROUND: " << roundCounter + 1 << std::endl;
	std::cout << "BLOCKS LEFT: " << currentBlockCount << std::endl;
	std::cout << "CURRENT SCORE: " << board.CalculateScore() << std::endl;
	std::cout << "FAILED ATTEMPS: " << failedAttemps << std::endl;
	std::cout << "LAST MOVE: " << std::endl;
	std::cout << "BLOCK X: " << currentBlock.rowOffset << " BLOCK Y: " << currentBlock.columnOffset << std::endl;
}

void Engine::SetPaused(bool pause)
{
	isPaused = pause;
}

void Engine::TogglePaused()
{
	isPaused = !isPaused;
}

void Engine::ApplyEvents(std::vector<Event> events)
{
	currentInputEvents = events;
}

EngineSnapshot Engine::GetSnapshot() const
{
	std::lock_guard<std::mutex> lock(stateMtx_);
	return BuildSnapshotLocked();
}

EngineSnapshot Engine::BuildSnapshotLocked() const
{
	EngineSnapshot snap;

	snap.currentBlockTiles.clear();
	for (Position item : currentBlock.tiles) {
		snap.currentBlockTiles.push_back(BlockSquarePosition{ item.row,item.column });
	}

	snap.currentBlockColumnOffset = currentBlock.columnOffset;
	snap.currentBlockRowOffset = currentBlock.rowOffset;

	snap.totalScore = totalScore;
	snap.roundScore = roundScore;
	snap.round = roundCounter;
	snap.blocksLeft = currentBlockCount;

	for (int row = 0; row < 12; ++row) {
		for (int col = 0; col < 6; ++col) {
			snap.grid[row][col] = board.grid[row + 4][col];
			snap.ramp_grid[row][col] = board.ramp->grid[row][col];
		}
	}
	return snap;
}

void Engine::ProcessMove(MoveCommand mc)
{

 	switch (mc) {
	case MoveCommand::MoveLeft:
		MoveBlockLeft();
		break;
	case MoveCommand::MoveRight:
		MoveBlockRight();
		break;
	case MoveCommand::RotateClockwise:
		RotateBlock();
		break;
	case MoveCommand::RotateCounterClockwise:
		RotateBlock(); // Popraw
		break;
	case MoveCommand::FlipHorizontally:
		currentBlock.FlipHorizontally();
		break;
	case MoveCommand::FlipVertically:
		currentBlock.FlipVertically();
		break;
	case MoveCommand::MoveDown:
		MoveBlockDown();
		break;
	case MoveCommand::Discard:
		break;
	}

}

void Engine::MoveBlockLeft()
{
	if (gameOver) return;
	currentBlock.Move(0, -1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, 1);
}

void Engine::MoveBlockRight()
{
	if (gameOver) return;
	currentBlock.Move(0, 1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, -1);
}



void Engine::MoveBlockDown() {
	if (gameOver) return;
	while (1) {
		currentBlock.Move(1, 0);
		if (IsBlockOutside() || BlockFits() == false) {
			if (IsBlockInBufferZone()) { // No space on the board / Exits before the block can be locked
				currentBlock.ResetPosition();
				failedAttemps += 1;
				return;
			}
			currentBlock.Move(-1, 0);
			LockBlock();
			failedAttemps = 0;
			return;
		}
	}
}

bool Engine::IsBlockOutside()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (board.IsCellOutside(item.row, item.column)) {
			return true;
		}
	}
	return false;
}

bool Engine::IsBlockInBufferZone()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (item.row < 5) {
			return true;
		}
	}

	return false;
}

void Engine::RotateBlock()
{
	if (gameOver) return;
	currentBlock.Rotate();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.UndoRotation();
}

void Engine::RotateBlockLeft()
{

}


void Engine::LockBlock()
{
	//TEMP
	if (!BlockFits() || blocks.size() == 0) {
		ChangeState(GameState::Transition);
		return;
	}
	//TEMP

	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		board.WriteToGrid(item.row, item.column, currentBlock.id);
	}

	if (blocks.size() == 0 ) {
		ChangeState(GameState::Transition);
		return;
	}
	currentBlock = GetRandomBlock();
}

bool Engine::BlockFits()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (board.IsCellEmpty(item.row, item.column) == false) return false;
	}
	return true;
}

void Engine::Reset()
{
	board.Initialize();
	blocks = GetAllBlocks();
	currentBlock = GetStartingBlock();
}