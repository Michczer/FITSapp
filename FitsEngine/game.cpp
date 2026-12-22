#pragma once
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

	gameOver = false;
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
		RotateBlockLeft();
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
		DiscardBlock();
		break;
	}

	CalculateScore();
	currentBlockCount = blocks.size();
}

void Game::ProcessFinalMove(FinalMoveCommand fmc)
{
	if (fmc.discard) ProcessMove(MoveCommand::Discard);
	if (fmc.flip_h) ProcessMove(MoveCommand::FlipHorizontally);
	if (fmc.flip_v) ProcessMove(MoveCommand::FlipVertically);

	int rotationCount = fmc.rotation;

	/*for (int i = 0; i < fmc.rotation; i++) {
		ProcessMove(MoveCommand::RotateClockwise);
	}*/

	while (rotationCount != 0) {
		if (rotationCount < 0) {
			ProcessMove(MoveCommand::RotateCounterClockwise);
			rotationCount += 1;
			continue;
		}
		if (rotationCount > 0) {
			ProcessMove(MoveCommand::RotateClockwise);
			rotationCount -= 1;
			continue;
		}
	}
	
	int moveCount = fmc.moveOffset - currentBlock.columnOffset;
	
	// GHS chce ruch względem lewej krawędzi, HS chce ruch względem aktualnej pozycji

	while (moveCount != 0) {
		if (moveCount < 0) {
			ProcessMove(MoveCommand::MoveLeft);
			moveCount += 1;
			continue;
		}
		if (moveCount > 0) {
			ProcessMove(MoveCommand::MoveRight);
			moveCount -= 1;
			continue;
		}
	}

	//for (int i = 0; i < 10; i++) { //Wyrównanie kafelka do lewej ściany dla prostszej symulacji // Potencjalnie do przerobienia
	//	ProcessMove(MoveCommand::MoveLeft);
	//}

	//for (int i = 0; i < fmc.moveOffset; i++) {//Ruch
	//	ProcessMove(MoveCommand::MoveRight);
	//}
	if(fmc.play) ProcessMove(MoveCommand::MoveDown);

}

void Game::Reset()
{
	board.Initialize();
	blocks = GetAllBlocks();
	currentBlock = GetStartingBlock();
	
	score = 0;
	failedAttemps = 0;
	
}

void Game::SetRamp(Ramp* ramp)
{
	board.InsertRamp(ramp);
}

void Game::SetRound(int rnd)
{
	round = rnd;
}

Block Game::GetCurrentBlock() const
{
	return currentBlock;
}

void Game::GetBoard() const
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

void Game::DiscardBlock()
{
	if (blocks.size() == 0) {
		gameOver = true;
		return;
	}
	currentBlock = GetRandomBlock();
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
	if (gameOver) return;
	currentBlock.Move(0, -1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, 1);
}

void Game::MoveBlockRight()
{
	if (gameOver) return;
	currentBlock.Move(0, 1);
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Move(0, -1);
}

void Game::MoveBlockDown()
{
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

void Game::RotateBlockLeft()
{
	if (gameOver) return;
	currentBlock.Rotate();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.UndoRotation();
}

void Game::RotateBlockRight()
{
	if (gameOver) return;
	currentBlock.UndoRotation();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.Rotate();
}

void Game::FlipBlockHorizontally()
{
	if (gameOver) return;
	currentBlock.FlipHorizontally();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.FlipHorizontally();
}

void Game::FlipBlockVertically()
{
	if (gameOver) return;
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
		gameOver = true;
		return;
	}
	//TEMP

	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		board.WriteToGrid(item.row, item.column, currentBlock.id);
	}

	if (blocks.size() == 0) {
		gameOver = true;
		return;
	}
	currentBlock = GetRandomBlock();
}

void Game::CalculateScore()
{
	score = board.CalculateScore();
}