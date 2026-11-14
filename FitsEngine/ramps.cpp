#include "ramp.h"

class RoundOneRamp :public Ramp {
public:
	RoundOneRamp() : Ramp() {
		id = 1;
        
        shapes = false;
	}
};

class RoundTwoRamp :public Ramp {
public:
    RoundTwoRamp() : Ramp() {
        id = 2;

        grid[2][2] = 3;
        grid[3][4] = 1;
        grid[4][1] = 2;
        grid[6][5] = 3;
        grid[7][0] = 1;
        grid[7][1] = 1;
        grid[9][3] = 2;

        shapes = false;
    }
};

class RoundThreeRamp :public Ramp {
public:
    RoundThreeRamp() : Ramp() {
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

        shapes = false;
    }
};

class RoundFourRamp :public Ramp {
public:
    RoundFourRamp() : Ramp() {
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

        shapes = true;
    }
};