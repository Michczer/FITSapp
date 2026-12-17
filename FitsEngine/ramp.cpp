#include "ramp.h"

Ramp::Ramp()
{

	numRows = 12;
	numCols = 6;

	for (int row = 0; row < numRows; row++) {
		for (int column = 0; column < numCols; column++) {
			grid[row][column] = 0;
		}
	}
}

int Ramp::GetCellValue(int x, int y)
{
	return grid[x][y];
}

int Ramp::GetUncoveredDots(int grid[][6])
{
	int uncovered = 0;
	for (int row = 0; row < 12; row++) {
		for (int column = 0; column < 6; column++) {
			int sym = GetCellValue(row, column);
			bool isVisible = (grid[row + 4][column] == 0);

			if (sym == 0 && isVisible) {
				uncovered += 1;
			}
			if (sym != 0 && isVisible) {
				uncovered -= sym;
			}
		}
	}
	return uncovered;
}

int Ramp::GetBlockedDots(int grid[][6])
{
	int blocked = 0;
	for (int row = 0; row < 12; row++) {
		for (int column = 0; column < 6; column++) {
			int sym = GetCellValue(row, column);
			bool isVisible = (grid[row + 4][column] == 0);

			if (sym <= 0 && isVisible) {
				for (int current_row = row; current_row >= 0; current_row--) {
					if (grid[current_row + 4][column] != 0) {
						if (sym == 0) blocked += 1;
						if (sym < 0) blocked -= sym;
						break;
					}
				}

			}
		}
	}
	return blocked;
}

int Ramp::CalculateScore(int grid[][6]) ///////
{
	return 0;
}
