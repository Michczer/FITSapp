#include "game.h"

Game::Game()
{
	board = Board();

	blocks = GetAllBlocks();
	startingBlocks = GetStartingBlocks();
	currentBlock = GetStartingBlock();

	round = 0;
	failedAttemps = 0;
	score = 0;
	currentBlockCount = 0;
}

Game::~Game()
{
}

void Game::ProcessMove(MoveCommand mc)
{
	switch (mc) {
	case MoveCommand::MoveLeft:
		MoveBlockLeft();
		break;
	case MoveCommand::MoveRight:
		MoveBlockRight();
		break;
	case MoveCommand::RotateClockwise:
		RotateBlockRight();
		break;
	case MoveCommand::RotateCounterClockwise:
		RotateBlockLeft(); // Popraw
		break;
	case MoveCommand::FlipHorizontally:
		FlipBlockHorizontally();
		break;
	case MoveCommand::FlipVertically:
		FlipBlockVertically();
		break;
	case MoveCommand::MoveDown:
		MoveBlockDown();
		break;
	case MoveCommand::Discard:
		bool discard = true; // Wtedy w następnym kroku gra patrzy czy discard i ustawia go na false?
		break;
	}
}

void Game::Reset()
{
	board.Initialize();
	blocks = GetAllBlocks();
	currentBlock = GetStartingBlock();
}

void Game::SetRamp() //Ustawia wkładkę w board
{
}

Block Game::GetRandomBlock()
{
	int randomIndex = rand() % blocks.size();
	Block block = blocks[randomIndex];
	blocks.erase(blocks.begin() + randomIndex);
	return block;
}

Block Game::GetStartingBlock()
{
	int randomIndex = rand() % startingBlocks.size();
	Block startingBlock = startingBlocks[randomIndex];

	return startingBlock;
}

std::vector<Block> Game::GetAllBlocks()
{
	return { Block1(), Block2(), Block3(), Block4(), Block5(), Block6(), Block7(), Block8(), Block9(), Block10(), Block11(), Block12(), Block13(), Block14(), Block15(), Block16() };
}

std::vector<Block> Game::GetStartingBlocks()
{
	return { Block1(), Block10(), Block13(), Block16() };
}

void Game::MoveBlockLeft()
{
	currentBlock.Move(0, -1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, 1);
}

void Game::MoveBlockRight()
{
	currentBlock.Move(0, 1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, -1);
}

void Game::MoveBlockDown()
{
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

void Game::RotateBlockLeft()
{
	currentBlock.Rotate();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.UndoRotation();
}

void Game::RotateBlockRight()
{
	currentBlock.UndoRotation();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Rotate();
}

void Game::FlipBlockHorizontally()
{
	currentBlock.FlipHorizontally();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.FlipHorizontally();
}

void Game::FlipBlockVertically()
{
	currentBlock.FlipVertically();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.FlipVertically();
}

bool Game::IsBlockOutside()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (board.IsCellOutside(item.row, item.column)) {
			return true;
		}
	}
	return false;
}

bool Game::IsBlockInBufferZone()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (item.row < 5) {
			return true;
		}
	}

	return false;
}

bool Game::BlockFits()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (board.IsCellEmpty(item.row, item.column) == false) return false;
	}
	return true;
}

void Game::LockBlock()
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

	if (blocks.size() == 0) {
		ChangeState(GameState::Transition); //Send some signal to transition, change a variable idk
		return;
	}
	currentBlock = GetRandomBlock();
}
