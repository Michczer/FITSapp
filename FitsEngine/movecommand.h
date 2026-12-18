#pragma once

struct FinalMoveCommand {
	int moveOffset = 0;
	int rotationState = 0;
    bool flip = false;
	bool discard = false;
    double heuristic_score = -9999999;
};

enum class MoveCommand {
    MoveLeft,
    MoveRight,
    RotateClockwise,
    RotateCounterClockwise,
    FlipVertically,
    FlipHorizontally,
    MoveDown,
    Discard,
    Wait
};