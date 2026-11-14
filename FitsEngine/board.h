#pragma once
#include <vector>
#include "ramps.cpp"

class Board {
public:
	Board();
	void Initialize();
	void Print();
	void InsertRamp(Ramp ramp);
	bool IsCellOutside(int row, int column);
	bool IsCellEmpty(int row, int column);
	int CalculateScore(int round);
	int grid[12][6];

	void TempPrintRamp();
private:
	bool IsRowFull(int row);
	int numRows;
	int numCols;
	Ramp ramp;
};