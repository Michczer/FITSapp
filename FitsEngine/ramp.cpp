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

int Ramp::CalculateScore(int grid[][6]) ///////
{
	return 0;
}
