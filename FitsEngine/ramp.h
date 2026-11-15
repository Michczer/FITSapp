#pragma once
#include <map>
#include "position.h"
class Ramp {
public:
	Ramp();
	int GetCellValue(int x, int y);
	int id;
	int grid[12][6];
protected:
};