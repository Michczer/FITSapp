#pragma once

struct FinalMoveCommand { //Użyte do analizu ruchu po skończeniu wykonywania go, 
	int moveOffset;
	int rotationState;
	bool discard;
};

enum class MoveCommand {
    MoveLeft,
    MoveRight,
    RotateClockwise,
    //RotateCounterClockwise,
    //FlipVertically,
    FlipHorizontally,
    MoveDown,
    Discard,
    Wait
};