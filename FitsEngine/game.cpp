#include "game.h"

Game::Game()
{
	board = Board();
	blocks = GetAllBlocks();
	startingBlocks = GetStartingBlocks();
	currentBlock = GetStartingBlock();
	currentState = GameState::Playing;
	roundCounter = 0;
	failedAttemps = 0;
	totalScore = 0;

	r1 = RoundOneRamp();
	r2 = RoundTwoRamp();
	r3 = RoundThreeRamp();
	r4 = RoundFourRamp();
	ramps = { &r1, &r2, &r3, &r4 };

	board.InsertRamp(ramps[roundCounter]);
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

std::vector<Ramp*> Game::GetRamps() {
	RoundOneRamp r1;
	RoundTwoRamp r2;
	RoundThreeRamp r3;
	RoundFourRamp r4;
	std::vector<Ramp*> rmp = { &r1, &r2, &r3, &r4 };
	return rmp;
}

void Game::ChangeStrategy(PlayerStrategy* strategy)
{
	currentStrategy = strategy;
}

void Game::ChangeState(GameState nextState)
{
	currentState = nextState;

	switch (currentState) {
	case GameState::Transition:
		totalScore += board.CalculateScore(roundCounter);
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

void Game::Update()
{
	if (!currentStrategy) return;

	switch (currentState) {
	case GameState::MainMenu:
		break;
	case GameState::GameOver:
		break;
	case GameState::Paused:
		break;
	case GameState::Playing:
		//Pobieramy ruch od gracza/strategii/kontrolera
		//Wykonujemy podany ruch
		currentStrategy->GetNextMove(*this);
		ProcessMove();

		if (currentStrategy->lastMoveCommand.discard) {
			if (blocks.size() == 0) {
				ChangeState(GameState::Transition);
				break;
			}
			currentBlock = GetRandomBlock();
			break;
		}

		MoveBlockDown();
		break;
	}

}

void Game::StartNewGame()
{
	Reset();
	currentBlock = GetStartingBlock();
	roundCounter = 0;
	totalScore = 0;
	failedAttemps = 0;
	board.InsertRamp(ramps[roundCounter]);
	ChangeState(GameState::Playing);
}

void Game::StartNextRound()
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

int Game::blocksLeft()
{
	return blocks.size();
}


void Game::ProcessMove()
{
	int moveOffset = currentStrategy->lastMoveCommand.moveOffset;
	int rotationState = currentStrategy->lastMoveCommand.rotationState;
	bool discard = currentStrategy->lastMoveCommand.discard;

	if (discard) {
		failedAttemps = 0;
		return;
	}
	for (int i = 0; i < rotationState; i++) {
		RotateBlock();
	}

	if (moveOffset > 0) {
		for (int i = 0; i < moveOffset; i++) MoveBlockRight();
	}
	else if (moveOffset < 0) {
		for (int i = 0; i < moveOffset; i++) MoveBlockLeft();
	}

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


// Powinienem zrobić coś w stylu przeniesienie bloku na dół, sprawdzenie czy ruch jest poprawny, i jak nie to cofnięcie
// Pewnie jakaś reset block metoda
// Jak nie ma żadnych poprawnych ruchów to skipujemy
// Zakończneie MoveBlockDown bez zlockowania kafelka powinno przejść do wyboru nastepnego ruchu
void Game::MoveBlockDown() {
	if (gameOver) return;
	while (1) {
		currentBlock.Move(1, 0);
		if (IsBlockOutside() || BlockFits() == false) {
			if (IsBlockInBufferZone()) { // No space on the board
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

void Game::RotateBlock()
{
	if (gameOver) return;
	currentBlock.Rotate();
	if (IsBlockOutside() || BlockFits() == false) currentBlock.UndoRotation();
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

	if (blocks.size() == 0 ) {
		ChangeState(GameState::Transition);
		return;
	}
	currentBlock = GetRandomBlock();
}

bool Game::BlockFits()
{
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (board.IsCellEmpty(item.row, item.column) == false) return false;
	}
	return true;
}

void Game::Reset()
{
	board.Initialize();
	blocks = GetAllBlocks();
	currentBlock = GetStartingBlock();
}