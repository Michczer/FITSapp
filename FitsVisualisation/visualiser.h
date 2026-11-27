#pragma once
#include "game.h"
#include "RenderSnapshot.h"

class Visualiser {
public:
	Visualiser();
	~Visualiser();
	void DrawGame(RenderSnapshot snap);
	bool ShouldClose();
	RenderSnapshot snapshot;
private:
	void DrawGrid();
	void DrawGridShapes();
	void DrawGridBlocks();
	void DrawActiveBlock();
	void DrawUI();
};