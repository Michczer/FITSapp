#pragma once
#include <map>
#include "position.h"
class Ramp {
public:
	Ramp();
	int GetCellValue(int x, int y);
	virtual int GetUncoveredDots(int grid[][6]);
	virtual int GetBlockedDots(int grid[][6]);
	virtual int CalculateScore(int grid[][6]);
	int id;
	int grid[12][6];
private:

protected:
	int numRows;
	int numCols;
};