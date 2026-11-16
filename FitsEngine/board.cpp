#include "board.h"
#include <iostream>

Board::Board() {
	numRows = 12;
	numCols = 6;
	Initialize();
}

void Board::Initialize() {
	for (int row = 0; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			grid[row][column] = 0;
		}
	}
}

void Board::Print()
{

	for (int row = 0; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			if (grid[row][column] == 0) {
				std::cout << "." << " ";
			}
			else {
				std::cout << grid[row][column]%10 << " ";
			}
		}
		std::cout << std::endl;
	}
}


bool Board::IsCellOutside(int row, int column)
{
	if (row >= 0 && row < numRows && column >= 0 && column < numCols) {
		return false;
	}
	return true;
}

bool Board::IsCellEmpty(int row, int column)
{
	if (grid[row][column] == 0) return true;
	return false;
}


int Board::CalculateScore(int round) // Rozłożyć
{
	return ramp.CalculateScore(grid);
}

void Board::TempPrintRamp()
{
	for (int row = 0; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			std::cout << ramp.grid[row][column] << " ";
		}
		std::cout << std::endl;
	}
}

void Board::InsertRamp(Ramp ramp)
{
	this->ramp = ramp;
	return;
}

bool Board::IsRowFull(int row)
{
	for (int column = 0; column < numCols; column++) {
		if (grid[row][column] == 0) {
			return false;
		}
	}
	return true;
}