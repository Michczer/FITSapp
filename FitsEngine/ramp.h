#pragma once
#include <map>
#include "position.h"
class Ramp {
public:
	Ramp();
	int GetCellValue(int x, int y);
	virtual int CalculateScore(int grid[][6]);
	int id;
	int grid[12][6];
private:

protected:
	int numRows;
	int numCols;
};