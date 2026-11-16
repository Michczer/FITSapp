#pragma once
#include "ramp.h"

// Subclass 1
class RoundOneRamp : public Ramp {
public:
    RoundOneRamp();
    int CalculateScore(int grid[][6]) override;
    bool IsRowFull(int grid[][6], int row);
};

// Subclass 2
class RoundTwoRamp : public Ramp {
public:
    RoundTwoRamp();
    int CalculateScore(int grid[][6]) override;
};

// Subclass 3
class RoundThreeRamp : public Ramp {
public:
    RoundThreeRamp();
    int CalculateScore(int grid[][6]) override;
};

// Subclass 4
class RoundFourRamp : public Ramp {
public:
    RoundFourRamp();
    int CalculateScore(int grid[][6]) override;
};