#include "engine.h"
#include <iostream>
#include "greedyheuristicstrategy.h"

Engine::Engine()
{
	game = Game();

	currentState = GameState::Playing;
	roundCounter = 0;

	totalScore = 0;
	roundScore = 0;

	r1 = RoundOneRamp();
	r2 = RoundTwoRamp();
	r3 = RoundThreeRamp();
	r4 = RoundFourRamp();
	ramps = { &r1, &r2, &r3, &r4 };

	game.SetRamp(ramps[roundCounter]);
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
		//totalScore += game.score;
		//roundCounter += 1;
		break;
	case GameState::GameOver:
		roundCounter = 0;

		ChangeState(GameState::Playing);
		//gameOver = true;
		break;
	case GameState::Paused:
		break;
	case GameState::Playing:
		break;
	}
}

void Engine::Update()
{
	if (!currentStrategy) return;
	if (isPaused) return;

	switch (currentState) {
	case GameState::Transition:
		StartNextRound();
		break;
	case GameState::Playing:

		MoveCommand nextMove = MoveCommand::Wait;

		if (!currentInputEvents.empty()) {
			nextMove = currentStrategy->GetNextMove(currentInputEvents.front().type, game); // Daj event type jako domyślny argument?
		}
		else {
			nextMove = currentStrategy->GetNextMove(EventType::Wait, game);
		}

		//game.ProcessMove(nextMove);

		GreedyHeuristicStrategy ghs = GreedyHeuristicStrategy();
		FinalMoveCommand fmc = ghs.GetNextMoveTest(EventType::Wait, game);
		game.ProcessFinalMove(fmc);

		roundScore = game.score;

		if (game.gameOver) {
			game.gameOver = false;
			ChangeState(GameState::Transition);
		}
		
		break;
	}

}

void Engine::StartNewGame()
{
	roundCounter = 0;
	totalScore = 0;

	game.Reset();
	game.SetRamp(ramps[roundCounter]);

	ChangeState(GameState::Playing);
}

void Engine::StartNextRound()
{
	if (roundCounter == 3) // Koneic gry // nie pyta w tym momencie o input więc po prostu kończy/restartuje grę
	{
		//ChangeState(GameState::GameOver); //Chwilowo od razu restartujemy
		StartNewGame();
	}
	else
	{
		bool cont = true;
		if (!currentInputEvents.empty()) cont = currentStrategy->ContinueToNextRound(currentInputEvents.front().type);
		else cont = currentStrategy->ContinueToNextRound(EventType::Wait);

		cont = true;

		if (cont) {
			roundCounter += 1;
			totalScore += game.score;
			game.Reset();
			game.SetRamp(ramps[roundCounter]);
			ChangeState(GameState::Playing);
			return;
		}
	}
}

void Engine::DebugPrint()
{
	system("cls");
	std::cout << "--[BOARD]--" << std::endl;
	game.board.Print();
	std::cout << "Uncovered " << game.board.GetUncoveredDots() << std::endl;
	std::cout << "Blocked " << game.board.GetBlockedDots() << std::endl;
	std::cout << "Height " << game.board.GetMaxHeight() << std::endl;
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
	
	Block cb = game.GetCurrentBlock();

	for (Position item : cb.tiles) {
		snap.currentBlockTiles.push_back(BlockSquarePosition{ item.row,item.column });
	}

	snap.currentBlockColumnOffset = cb.columnOffset;
	snap.currentBlockRowOffset = cb.rowOffset;

	snap.totalScore = totalScore;
	snap.roundScore = roundScore;
	snap.round = roundCounter;
	snap.blocksLeft = game.currentBlockCount;

	for (int row = 0; row < 12; ++row) {
		for (int col = 0; col < 6; ++col) {
			snap.grid[row][col] = game.board.grid[row + 4][col];
			snap.ramp_grid[row][col] = game.board.ramp->grid[row][col];
		}
	}
	return snap;
}