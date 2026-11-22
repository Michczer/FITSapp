#include <iostream>
#include <Windows.h>
#include "game.h"
#include "randomstrategy.cpp"




int main() {

	Game game = Game();
	RandomStrategy RS = RandomStrategy();


	game.board.Print();
	game.ChangeStrategy(&RS);

	while (1) {
		system("cls");

		game.Update();


		//TEMP
		std::cout << "--[BOARD]--"<< std::endl;
		game.board.Print();
		std::cout << "CURRENT ROUND: " << game.roundCounter + 1 << std::endl;
		std::cout << "BLOCKS LEFT: " << game.blocksLeft() << std::endl;
		std::cout << "CURRENT SCORE: " << game.board.CalculateScore() << std::endl;
		std::cout << "FAILED ATTEMPS: " << game.failedAttemps << std::endl;
		std::cout << "LAST MOVE: " << std::endl;
		std::cout << "BLOCK X: " << game.currentBlock.rowOffset << " BLOCK Y: " << game.currentBlock.columnOffset << std::endl;
		std::cout << "    " << game.currentStrategy->lastMoveCommand.moveOffset << std::endl;
		std::cout << "    " << game.currentStrategy->lastMoveCommand.rotationState << std::endl;
		std::cout << "    " << game.currentStrategy->lastMoveCommand.discard << std::endl;
		//std::cout << "CURRENT RAMP: " << std::endl;
		//game.board.TempPrintRamp();

		// PLAYER INPUT
		// Each loop the strategy is only asked for one action at a time, move left/right, rotate, etc.
		// It will be in some kind of ASK-FOR-INPUT state till the MOVE-DOWN command is executed
		// Since it moves the block "real-time" it should help with human inputs and display
		// Then at the end the whole move can be calculated as a difference between starting and final state

		if (game.gameOver) break;

		Sleep(200);
	}
	std::cout << "Score: " << game.totalScore << std::endl;
}