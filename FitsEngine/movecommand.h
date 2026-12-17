#pragma once

struct FinalMoveCommand {
	int moveOffset;
	int rotationState;
	bool discard;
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