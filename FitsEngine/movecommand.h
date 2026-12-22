#pragma once

struct FinalMoveCommand {
	int moveOffset = 0;
	int rotation = 0;
    bool flip_h = false;
    bool flip_v = false;
	bool discard = false;
    bool play = false;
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