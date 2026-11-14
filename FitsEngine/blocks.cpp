#include "block.h"
#include "position.h"

class LBlock :public Block {
public:
	LBlock() {
		id = 1;
		tiles = { Position(0,2), Position(1, 0), Position(1,1), Position(1,2) };
		cells[1] = { Position(0,1), Position(1, 1), Position(2,1), Position(2,2) };
		cells[2] = { Position(1,0), Position(1, 1), Position(1,2), Position(2,0) };
		cells[3] = { Position(0,0), Position(0, 1), Position(1,1), Position(2,1) };
		Move(0, 0);
	}
};

class JBlock :public Block {
public:
	JBlock() {
		id = 2;
		tiles = { Position(0,0), Position(1, 0), Position(1,1), Position(1,2) };
		cells[1] = { Position(0,1), Position(0, 2), Position(1,1), Position(2,1) };
		cells[2] = { Position(1,0), Position(1, 1), Position(1,2), Position(2,2) };
		cells[3] = { Position(0,1), Position(1, 1), Position(2,0), Position(2,1) };
		Move(0, 0);
	}
};

class IBlock :public Block {
public:
	IBlock() {
		id = 3;
		tiles = { Position(1,0), Position(1, 1), Position(1,2), Position(1,3) };
		cells[1] = { Position(0,2), Position(1, 2), Position(2,2), Position(3,2) };
		cells[2] = { Position(2,0), Position(2, 1), Position(2,2), Position(2,3) };
		cells[3] = { Position(0,1), Position(1, 1), Position(2,1), Position(3,1) };
		Move(-1, 0);
	}
};

class OBlock :public Block {
public:
	OBlock() {
		id = 4;
		tiles = { Position(0,0), Position(0, 1), Position(1,0), Position(1,1) };
		cells[1] = { Position(0,0), Position(0, 1), Position(1,0), Position(1,1) };
		cells[2] = { Position(0,0), Position(0, 1), Position(1,0), Position(1,1) };
		cells[3] = { Position(0,0), Position(0, 1), Position(1,0), Position(1,1) };
		Move(0, 0);
	}
};

class SBlock :public Block {
public:
	SBlock() {
		id = 5;
		tiles = { Position(0,1), Position(0, 2), Position(1,0), Position(1,1) };
		cells[1] = { Position(0,1), Position(1, 1), Position(1,2), Position(2,2) };
		cells[2] = { Position(1,1), Position(1, 2), Position(2,0), Position(2,1) };
		cells[3] = { Position(0,0), Position(1, 0), Position(1,1), Position(2,1) };
		Move(0, 0);
	}
};

class TBlock :public Block {
public:
	TBlock() {
		id = 6;
		tiles = { Position(0,1), Position(1, 0), Position(1,1), Position(1,2) };
		cells[1] = { Position(0,1), Position(1, 1), Position(1,2), Position(2,1) };
		cells[2] = { Position(1,0), Position(1, 1), Position(1,2), Position(2,1) };
		cells[3] = { Position(0,1), Position(1, 0), Position(1,1), Position(2,1) };
		Move(0, 0);
	}
};

class ZBlock :public Block {
public:
	ZBlock() {
		id = 7;
		tiles = { Position(0,0), Position(0, 1), Position(1,1), Position(1,2) };
		cells[1] = { Position(0,2), Position(1, 1), Position(1,2), Position(2,1) };
		cells[2] = { Position(1,0), Position(1, 1), Position(2,1), Position(2,2) };
		cells[3] = { Position(0,1), Position(1, 0), Position(1,1), Position(2,0) };
		Move(0, 0);
	}
};

class Block1 :public Block {
public:
	Block1() {
		id = 1;
		Move(0, 0);
	}
};