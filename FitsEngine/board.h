#pragma once
#include <vector>
#include "ramps.h"

class Board {
public:
	Board();
	void Initialize();
	void Print();
	void InsertRamp(Ramp* r);
	void WriteToGrid(int x, int y, int value);
	bool IsCellOutside(int row, int column);
	bool IsCellEmpty(int row, int column);
	int GetUncoveredDots();
	int GetBlockedDots();
	int GetMaxHeight();
	int CalculateScore();
	int grid[16][6];

	void TempPrintRamp();
	Ramp* ramp;
private:
	int numRows;
	int numCols;
};