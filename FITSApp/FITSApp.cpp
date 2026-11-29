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

	snap.totalScore = game.totalScore;
	snap.roundScore = game.roundScore;
	snap.round = game.roundCounter;
	snap.blocksLeft = game.currentBlockCount;

	for (int row = 0; row < 12; ++row) {
		for (int col = 0; col < 6; ++col) {
			snap.grid[row][col] = game.board.grid[row+4][col];
			snap.ramp_grid[row][col] = game.board.ramp->grid[row][col];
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

		
		game.Update();
		game.DebugPrint();
		snap = make_snapshot(game);
		visualiser.DrawGame(snap);

		if (game.gameOver) break;
		Sleep(50);
	}
}