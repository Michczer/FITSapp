#pragma once
#include "game.h"
#include <vector>

struct RenderSnapshot {
    int grid[12][6]{};
    int grid_width = 6;
    int grid_height = 12;

    std::vector<Position> currentBlockTiles;
    int currentBlockColumnOffset = 0;
    int currentBlockRowOffset = 0;
   
    int TotalScore = 0;
    int RoundScore = 0;

    int round = 0;
    int blocksLeft = 0;
};