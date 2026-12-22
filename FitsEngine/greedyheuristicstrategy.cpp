#include "greedyheuristicstrategy.h"
#include "game.h"

GreedyHeuristicStrategy::GreedyHeuristicStrategy()
{
}

FinalMoveCommand GreedyHeuristicStrategy::GetNextMove(EventType event, Game game)
{
    FinalMoveCommand best;
    for (int rot = 0; rot < 8; rot++) { // Przejdź przez 8 stanów obrotu/przewrotu
        for (int pos = 0; pos < 6; pos++) { //Przejdź przez wszystkie kolumny
            Game sim = game; // Skopiuj stan gry
            bool flip = false;
            bool legal = true;

            if (rot > 3) { // Ustaw flip w drugiej polowy pętli for
                flip = true;
                sim.ProcessMove(MoveCommand::FlipHorizontally);
            }

            for (int i = 0; i < rot; i++) { //Obrót
                sim.ProcessMove(MoveCommand::RotateClockwise);
            }

            for (int i = 0; i < 10; i++) { //Wyrównanie kafelka do lewej ściany dla prostszej symulacji // Potencjalnie do przerobienia
                sim.ProcessMove(MoveCommand::MoveLeft);
            }

            for (int i = 0; i < pos; i++) {//Ruch
                sim.ProcessMove(MoveCommand::MoveRight);
            }
            int blockPosition = sim.GetCurrentBlock().columnOffset;


            sim.ProcessMove(MoveCommand::MoveDown);
            if (sim.failedAttemps > 0) legal = false;

            double score = Evaluate(sim, game.board.CalculateScore());
            if (score > best.heuristic_score && legal) {
                best = FinalMoveCommand{ blockPosition, rot, flip, false, false, true, score};
            }
        }
    }

    //Sprawdzanie odrzucenia kafelka
    Game sim = game;
    sim.ProcessMove(MoveCommand::Discard);
    double skip_score = Evaluate(sim, game.board.CalculateScore());
    if (skip_score > best.heuristic_score || game.failedAttemps > 10) {
        best = FinalMoveCommand{ 0, 0, false, false, true, true, skip_score };
    }

    return best;
}

bool GreedyHeuristicStrategy::ContinueToNextRound(EventType event)
{
    return true;
}

double GreedyHeuristicStrategy::Evaluate(Game after, int score_before)
{
    int delta_score = after.board.CalculateScore() - score_before;
    int holes = after.board.GetBlockedDots();
    int height = after.board.GetMaxHeight();
    int uncovered = after.board.GetUncoveredDots();

   
    return (delta_score * 5.0)
        - (holes * 4.0)
        - (height * 0.5)
        - (uncovered * 0.25);
}
