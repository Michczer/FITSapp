#pragma once
#include "block.h"
#include "position.h"


class Block1 :public Block {
public:
	Block1() {
		id = 1;
		tiles = { Position(1,0), Position(1, 1), Position(1,2), Position(1,3), Position(2,2)};
		Move(0, 1);
	}
};

class Block2 :public Block {
public:
	Block2() {
		id = 2;
		tiles = { Position(0,1), Position(1, 0), Position(1,1), Position(1,2) };
		Move(0, 2);
	}
};

class Block3 :public Block {
public:
	Block3() {
		id = 3;
		tiles = { Position(1,1), Position(1, 2), Position(1,3), Position(2,0), Position(2,1)};
		Move(0, 1);
	}
};

class Block4 :public Block {
public:
	Block4() {
		id = 4;
		tiles = { Position(0,1), Position(0, 2), Position(1,0), Position(1,1) };
		Move(0, 2);
	}
};

class Block5 :public Block {
public:
	Block5() {
		id = 5;
		tiles = { Position(1,0), Position(1, 1), Position(1,2), Position(2,2) };
		Move(0, 2);
	}
};


class Block6 :public Block {
public:
	Block6() {
		id = 6;
		tiles = { Position(1,0), Position(1, 1), Position(1,2), Position(2,0), Position(2,2)};
		Move(0, 2);
	}
};

class Block7 :public Block {
public:
	Block7() {
		id = 7;
		tiles = { Position(1,0), Position(1, 1), Position(1,2) };
		Move(0, 2);
	}
};

class Block8 :public Block {
public:
	Block8() {
		id = 8;
		tiles = { Position(0,0), Position(0, 1), Position(0,2), Position(1,1), Position(2,1) };
		Move(0, 2);
	}
};

class Block9 :public Block {
public:
	Block9() {
		id = 9;
		tiles = { Position(0,0), Position(0, 1), Position(1,0) };
		Move(0, 3);
	}
};

class Block10 :public Block {
public:
	Block10() {
		id = 10;
		tiles = { Position(1,0), Position(1, 1), Position(1,2), Position(1,3), Position(2,0) };
		Move(0, 1);
	}
};

class Block11 :public Block {
public:
	Block11() {
		id = 11;
		tiles = { Position(0,0), Position(0, 1), Position(1,0), Position(1,1) };
		Move(0, 3);
	}
};

class Block12 :public Block {
public:
	Block12() {
		id = 12;
		tiles = { Position(0,1), Position(1,0), Position(1,1), Position(1,2), Position(2,1) };
		Move(0, 2);
	}
};

class Block13 :public Block {
public:
	Block13() {
		id = 13;
		tiles = { Position(0,1), Position(0,1), Position(1,0), Position(1,1), Position(1,2) };
		Move(0, 2);
	}
};

class Block14 :public Block {
public:
	Block14() {
		id = 14;
		tiles = { Position(0,1), Position(0,1), Position(1,1), Position(1,2), Position(2,2) };
		Move(0, 2);
	}
};

class Block15 :public Block {
public:
	Block15() {
		id = 15;
		tiles = { Position(0,1), Position(1,0), Position(1,1), Position(1,2), Position(2,2) };
		Move(0, 2);
	}
};

class Block16 :public Block {
public:
	Block16() {
		id = 16;
		tiles = { Position(0,0), Position(0,1), Position(0,2), Position(1,2), Position(2,2) };
		Move(0, 2);
	}
};