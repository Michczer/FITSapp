#pragma once
#include <vector>
#include <map>
#include "position.h"

class Block {
public:
	Block();
	int id;
	void Move(int rows, int columns);
	void Rotate();
	void UndoRotation();
	void FlipHorizontally();
	void FlipVertically();
	void ResetPosition();
	std::vector<Position> GetCellPositions();

	int rowOffset;
	int columnOffset;

	int fallbackColumnOffset;

	std::vector<Position> tiles;
private:
	int getGridSize();
	
protected:
};