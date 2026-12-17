#include "board.h"
#include <iostream>

Board::Board() {
	numRows = 16;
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
				if (row < 4) std::cout << "  ";
				else std::cout << "." << " ";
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

int Board::GetUncoveredDots()
{
	return ramp->GetUncoveredDots(grid);
}

int Board::GetBlockedDots()
{
	return ramp->GetBlockedDots(grid);
}

int Board::GetMaxHeight()
{
	int height = 0;
	int highest = 0;
	for (int row = 4; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			if (grid[row][column] != 0) {
				height = numRows - row;
				if (height > highest) highest = height;
			}
		}
	}
	return highest;
}

int Board::CalculateScore()
{
	return ramp->CalculateScore(grid);
}

void Board::TempPrintRamp()
{
	for (int row = 0; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			std::cout << ramp->grid[row][column] << " ";
		}
		std::cout << std::endl;
	}
}

void Board::InsertRamp(Ramp* r)
{
	ramp = r;
	return;
}

void Board::WriteToGrid(int x, int y, int value)
{
	grid[x][y] = value;
}