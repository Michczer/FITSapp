#include <iostream>
#include <Windows.h>
//Multithreading
#include <atomic>
#include <chrono>
#include <thread>

#include "engine.h"
#include "visualiser.h"
#include "eventqueue.h"
#include "randomstrategy.h"
#include "humanstrategy.h"
#include "greedyheuristicstrategy.h"
#include "screenstate.h"

int main() {

	Engine engine = Engine();
	Visualiser visualiser = Visualiser();

	RandomStrategy RS = RandomStrategy();
	HumanStrategy HS = HumanStrategy();
	GreedyHeuristicStrategy GHS = GreedyHeuristicStrategy();
	engine.SetStrategy(&GHS);

	//RenderSnapshot snap = make_snapshot(game);
	EngineSnapshot snap = engine.GetSnapshot();

	//Kolejki działań
	EventQueue uiToAppQueue;
	EventQueue appToEngineQueue;

	std::atomic<ScreenState> screen{ ScreenState::MainMenu };
	std::atomic<bool> running{ true };

	// Osobny wątek z grą
	std::thread gameThread([&]() {
		while (running.load(std::memory_order_acquire)) {

			auto engineEvents = appToEngineQueue.drain();

			if (screen.load(std::memory_order_acquire) == ScreenState::Playing) {
				engine.ApplyEvents(engineEvents);
				engine.Update();
				engine.DebugPrint();
			}

			std::this_thread::sleep_for(std::chrono::milliseconds(50));
		}
	});

	//Główny wątek z wizualizacją
	while (!visualiser.ShouldClose()) {
		EngineSnapshot snapshot = engine.GetSnapshot();
		visualiser.Visualise(uiToAppQueue, screen.load(std::memory_order_acquire), snapshot);

		for (const auto& ev : uiToAppQueue.drain()) { //Wykonanie działań i przekazanie ich dalej
			switch (ev.type) {
			case EventType::StartGame:
				engine.StartNewGame();
				screen.store(ScreenState::Playing, std::memory_order_release);
				break;

			case EventType::ReturnToMenu:
				screen.store(ScreenState::MainMenu, std::memory_order_release);
				break;

			case EventType::QuitApp:
				running.store(false, std::memory_order_release);
				break;

			case EventType::TogglePause:
				engine.TogglePaused();
				break;
			case EventType::MoveLeft:
			case EventType::MoveRight:
			case EventType::RotateLeft:
			case EventType::RotateRight:
			case EventType::FlipHorizontal:
			case EventType::FlipVertical:
			case EventType::Accept:
			case EventType::Discard:
				if (screen.load(std::memory_order_acquire) == ScreenState::Playing) {
					appToEngineQueue.push(ev);
				}
				break;
			}
		}

		if (!running.load(std::memory_order_acquire)) {
			break;
		}
	}

	// Zamknięcie wątków
	running.store(false, std::memory_order_release);
	if (gameThread.joinable()) {
		gameThread.join();
	}

}