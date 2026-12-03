#pragma once
#include "game.h"
#include "enginesnapshot.h"
#include "eventqueue.h"
#include "screenstate.h"


class Visualiser {
public:
	Visualiser();
	~Visualiser();
	void Visualise(EventQueue& queue, ScreenState screen, EngineSnapshot snap);
	bool ShouldClose();
	EngineSnapshot snapshot;
private:
	void DrawMainMenu(EventQueue& queue);
	void DrawGameplay(EventQueue& queue);
	void DrawGrid(int offsetX, int offsetY);
	void DrawGridShapes(int offsetX, int offsetY);
	void DrawGridBlocks(int offsetX, int offsetY);
	void DrawActiveBlock(int offsetX, int offsetY);
	void DrawUI(int offsetX, int offsetY);
};