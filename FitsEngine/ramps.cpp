#pragma once
#include "ramps.h"


// Ramp 1
RoundOneRamp::RoundOneRamp() : Ramp()
{
    id = 1;
}

int RoundOneRamp::CalculateScore(int grid[][6])
{
    int score = 0;

    for (int row = 0; row < numRows; row++) { //Punkty za pe³en rz¹d
        if (IsRowFull(grid, row)) score++;
    }

    for (int row = 0; row < 12; row++) { //Odejmowanie punktów za odkryte puste pola
        for (int column = 0; column < 6; column++) {
            int sym = GetCellValue(row, column);
            bool isVisible = (grid[row+4][column] == 0);

            if (sym == 0 && isVisible) {
                score -= 1;
            }
        }
    }
    return score;
}

bool RoundOneRamp::IsRowFull(int grid[][6], int row)
{
    for (int column = 0; column < numCols; column++) {
        if (grid[row+4][column] == 0) {
            return false;
        }
    }
    return true;
}


// Ramp 2
RoundTwoRamp::RoundTwoRamp() : Ramp()
{
    id = 2;

    grid[2][2] = 3;
    grid[3][4] = 1;
    grid[4][1] = 2;
    grid[6][5] = 3;
    grid[7][0] = 1;
    grid[7][1] = 1;
    grid[9][3] = 2;
}
int RoundTwoRamp::CalculateScore(int grid[][6])
{
    int score = 0;

    // Dodaj/Odejmij wartoœæ z wk³adki
    for (int row = 0; row < 12; row++) {
        for (int column = 0; column < 6; column++) {
            int sym = GetCellValue(row, column);
            bool isVisible = (grid[row+4][column] == 0);

            if (sym != 0 && isVisible) {
                score += sym;
            }

            if (sym == 0 && isVisible) { // Odejmowanie punktów za puste pola
                score -= 1;
            }
        }
    }
    return score;
}


// Ramp 3
RoundThreeRamp::RoundThreeRamp() : Ramp()
{
    id = 3;

    grid[0][0] = -5;
    grid[0][5] = -5;
    grid[1][1] = 1;
    grid[2][1] = 1;
    grid[3][4] = -5;
    grid[4][4] = 3;
    grid[4][5] = -5;
    grid[5][1] = 3;
    grid[6][1] = -5;
    grid[7][0] = -5;
    grid[8][0] = 2;
    grid[8][4] = 2;
    grid[8][5] = -5;
    grid[9][4] = 2;
    grid[10][2] = 5;
}

int RoundThreeRamp::CalculateScore(int grid[][6])
{
    int score = 0;

    // Dodaj/Odejmij wartoœæ z wk³adki
    for (int row = 0; row < 12; row++) {
        for (int column = 0; column < 6; column++) {
            int sym = GetCellValue(row, column);
            bool isVisible = (grid[row+4][column] == 0);

            if (sym != 0 && isVisible) {
                score += sym;
            }

            if (sym == 0 && isVisible) { // Odejmowanie punktów za puste pola
                score -= 1;
            }
        }
    }
    return score;
}


// Ramp 4
RoundFourRamp::RoundFourRamp() : Ramp()
{
    id = 4;

    grid[1][4] = 1;
    grid[2][2] = 1;
    grid[3][5] = 2;
    grid[4][0] = 3;
    grid[6][2] = 2;
    grid[6][3] = 3;
    grid[7][5] = 5;
    grid[8][1] = 4;
    grid[9][4] = 4;
    grid[10][0] = 5;
}

int RoundFourRamp::CalculateScore(int grid[][6])
{

    int score = 0;

    int visibleCounts[6] = { 0 };

    for (int row = 0; row < 12; row++) {
        for (int column = 0; column < 6; column++) {
            int sym = GetCellValue(row, column);
            bool isVisible = (grid[row+4][column] == 0);

            if (sym >= 1 && sym <= 5) {
                if (isVisible) {
                    visibleCounts[sym]++;
                }
            }

            if (sym == 0 && isVisible) { // Odejmowanie punktów za puste pola
                score -= 1;
            }
        }
    }

    //Sprawdzanie par
    for (int i = 1; i <= 5; ++i) {
        if (visibleCounts[i] == 2) {
            score += 3;
        }
        else if (visibleCounts[i] == 1) {
            score -= 3;
        }
    }

    return score;
}
