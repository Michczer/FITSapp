#include <iostream>
#include <Windows.h>
#include "game.h"
#include "visualiser.h"
#include "randomstrategy.cpp"

RenderSnapshot make_snapshot(const Game& game) {
	RenderSnapshot snap;
	snap.currentBlockTiles = game.currentBlock.tiles;
	snap.currentBlockColumnOffset = game.currentBlock.columnOffset;
	snap.currentBlockRowOffset = game.currentBlock.rowOffset;

	snap.TotalScore = game.totalScore;
	snap.RoundScore = game.roundScore;
	snap.round = game.roundCounter;
	snap.blocksLeft = game.

	for (int row = 0; row < 12; ++row) {
		for (int col = 0; col < 6; ++col) {
			snap.grid[row][col] = game.board.grid[row+4][col];
		}
	}
	return snap;
}

int main() {

	Game game = Game();
	Visualiser visualiser = Visualiser();

	RandomStrategy RS = RandomStrategy();
	game.ChangeStrategy(&RS);

	RenderSnapshot snap = make_snapshot(game);

	while (!visualiser.ShouldClose()) {

		system("cls");
		game.Update();
		snap = make_snapshot(game);
		visualiser.DrawGame(snap);

		//TEMP
		std::cout << "--[BOARD]--"<< std::endl;
		game.board.Print();
		std::cout << "CURRENT ROUND: " << game.roundCounter + 1 << std::endl;
		std::cout << "BLOCKS LEFT: " << game.blocksLeft() << std::endl;
		std::cout << "CURRENT SCORE: " << game.board.CalculateScore() << std::endl;
		std::cout << "FAILED ATTEMPS: " << game.failedAttemps << std::endl;
		std::cout << "LAST MOVE: " << std::endl;
		std::cout << "BLOCK X: " << game.currentBlock.rowOffset << " BLOCK Y: " << game.currentBlock.columnOffset << std::endl;
		//std::cout << "CURRENT RAMP: " << std::endl;
		//game.board.TempPrintRamp();

		if (game.gameOver) break;
		Sleep(200);
	}
}