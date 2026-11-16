#pragma once
#include <map>
#include "position.h"
class Ramp {
public:
	Ramp();
	int GetCellValue(int x, int y);
	virtual int CalculateScore(int grid[][6]);
	int id;
	int grid[12][6]; //Moved to public temporarily for testing
private:

protected:
	int numRows;
	int numCols;
};