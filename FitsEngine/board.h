#pragma once
#include <vector>
#include "ramps.h"

class Board {
public:
	Board();
	void Initialize();
	void Print();
	void InsertRamp(Ramp ramp);
	void WriteToGrid(int x, int y, int value);
	bool IsCellOutside(int row, int column);
	bool IsCellEmpty(int row, int column);
	int CalculateScore(int round);
	int grid[16][6];

	void TempPrintRamp();
private:
	int numRows;
	int numCols;
	Ramp ramp;
};