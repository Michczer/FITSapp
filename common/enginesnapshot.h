#pragma once
#include <vector>

struct BlockSquarePosition {
    int x;
    int y;
};

struct EngineSnapshot {
    int grid[12][6]{};
    int ramp_grid[12][6]{};
    int grid_width = 6;
    int grid_height = 12;

    std::vector<BlockSquarePosition> currentBlockTiles;
    int currentBlockColumnOffset = 0;
    int currentBlockRowOffset = 0;

    int totalScore = 0;
    int roundScore = 0;

    int round = 0;
    int blocksLeft = 0;
};