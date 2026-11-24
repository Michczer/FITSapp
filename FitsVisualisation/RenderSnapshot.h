#pragma once

struct RenderSnapshot {
    int grid[12][6]{};
    int grid_width = 6;
    int grid_height = 12;

    int score = 0;
};