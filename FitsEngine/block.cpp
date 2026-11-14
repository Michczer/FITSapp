#pragma once
#include "block.h"
#include <algorithm>
#include <iostream>

Block::Block()
{
	cellSize = 30;
	rotationState = 0;
	rowOffset = 0;
	columnOffset = 0;

	positions = { Position(1,0), Position(1, 1), Position(1,2), Position(1,3) };
}

void Block::Move(int rows, int columns)
{
	rowOffset += rows;
	columnOffset += columns;
}

void Block::Rotate()
{
	rotationState++;
	if (rotationState == (int)cells.size()) rotationState = 0;
}

void Block::UndoRotation()
{
	rotationState--;
	if (rotationState - 1) rotationState = cells.size() - 1;
}

std::vector<Position> Block::GetCellPositions()
{
	std::vector<Position> tiles = cells[rotationState];
	std::vector<Position> movedTiles;
	for (Position item : tiles) {
		Position newPos = Position(item.row + rowOffset, item.column + columnOffset);
		movedTiles.push_back(newPos);
	}
	return movedTiles;

}

int Block::getGridSize()
{
	int maxVal = 0;
	for (Position item : positions) {
		maxVal = std::max(maxVal, std::max(item.row, item.column));
	}
	return maxVal + 1;
}

void Block::rotatePositionsClockwise()
{
	int n = getGridSize();

	for (Position& item : positions) {
		int old_x = item.column;
		int old_y = item.row;

		item.column = n - 1 - old_y;
		item.row = old_x;
	}
}

void Block::rotatePositionsCounterClockwise()
{
	int n = getGridSize();

	for (Position& item : positions) {
		int old_x = item.row;
		int old_y = item.column;

		item.row = n - 1 - old_y;
		item.column = old_x;
	}
}


void Block::printPositions()
{
	std::cout << "{ ";
	for (size_t i = 0; i < positions.size(); ++i) {
		std::cout << "Position(" << positions[i].row << ", " << positions[i].column << ")";
		if (i + 1 < positions.size()) std::cout << ", ";
	}
	std::cout << " }\n";
}


