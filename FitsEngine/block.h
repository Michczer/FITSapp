#pragma once
#include <vector>
#include <map>
#include "position.h"

class Block {
public:
	Block();
	int id;
	std::map<int, std::vector<Position>> cells;
	void Move(int rows, int columns);
	void Rotate();
	void UndoRotation();
	std::vector<Position> GetCellPositions();

	int getGridSize();
	void rotatePositionsClockwise();
	void rotatePositionsCounterClockwise();
	void printPositions();
private:
	int cellSize;
	int rotationState;
	int rowOffset;
	int columnOffset;
	
	//test
protected:
	std::vector<Position> positions;
};