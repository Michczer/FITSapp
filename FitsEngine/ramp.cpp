#include "ramp.h"

Ramp::Ramp()
{
	for (int row = 0; row < 12; row++) {
		for (int column = 0; column < 6; column++) {
			grid[row][column] = 0;
		}
	}
}

int Ramp::GetCellValue(int x, int y)
{
	return grid[x][y];
}
