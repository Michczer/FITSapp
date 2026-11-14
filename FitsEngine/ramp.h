#pragma once
#include <map>
#include "position.h"
class Ramp {
public:
	Ramp();
	int GetCellValue(int x, int y);
	int id;
	bool shapes;
	int grid[12][6];
protected:
};