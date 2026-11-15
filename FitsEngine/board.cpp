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
	int score = 0;

	switch (round) {
	case 0:
		//Punkt za rząd - R1
		for (int row = 0; row < numRows; row++) {
			if (IsRowFull(row)) score++;
		}
		break;
	case 1:
	case 2:
		// Dodaj/Odejmij wartość z wkładki
		for (int row = 0; row < 12; row++) {
			for (int column = 0; column < 6; column++) {
				int sym = ramp.GetCellValue(row, column);
				bool isVisible = (grid[row][column] == 0);

				if (sym != 0 && isVisible) {
					score += sym;	
				}
			}
		}

		break;
	case 3:
		// Kształty
		int visibleCounts[6] = { 0 };

		for (int row = 0; row < 12; row++) {
			for (int column = 0; column < 6; column++) {
				int sym = ramp.GetCellValue(row, column);
				bool isVisible = (grid[row][column] == 0);

				if (sym >= 1 && sym <= 5) {
					if (isVisible) {
						visibleCounts[sym]++;
					}
				}
			}
		}

		//Sprawdzanie par
		for (int i = 1; i <= 5; ++i) {
			if (visibleCounts[i] == 2) {
				score += 3; 
			}
			else if (visibleCounts[i] == 1) {
				score -= 3;
			}
		}
		break;
	}

	//Odejmowanie punktów za odkryte puste pola
	for (int row = 0; row < 12; row++) {
		for (int column = 0; column < 6; column++) {
			int sym = ramp.GetCellValue(row, column);
			bool isVisible = (grid[row][column] == 0);

			if (sym == 0 && isVisible) {
				score -= 1;
			}
		}
	}

	return score;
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