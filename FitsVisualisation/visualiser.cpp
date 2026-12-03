#include "visualiser.h"
#include <raylib.h>
#include "blockcolors.cpp"

Visualiser::Visualiser()
{
    InitWindow(800, 800, "FITS");
    SetTargetFPS(60);
}

Visualiser::~Visualiser()
{
    CloseWindow();
}

void Visualiser::Visualise(EventQueue& queue, ScreenState screen, EngineSnapshot snap)
{
    snapshot = snap;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    if (screen == ScreenState::MainMenu) {
        DrawMainMenu(queue);
    }
    else if (screen == ScreenState::Playing) {
        DrawGameplay(queue);
    }

    EndDrawing();
}

bool Visualiser::ShouldClose()
{
    return WindowShouldClose();
}

void Visualiser::DrawMainMenu(EventQueue& queue)
{
    DrawText("MAIN MENU", 320, 180, 32, DARKGRAY);
    DrawText("Press ENTER to Start Game", 270, 240, 20, GRAY);
    DrawText("Press ESC to Quit", 310, 275, 20, GRAY);

    if (IsKeyPressed(KEY_ENTER)) {
        queue.push({ EventType::StartGame });
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        queue.push({ EventType::QuitApp });
    }
}

void Visualiser::DrawGameplay(EventQueue& queue)
{
    DrawText("PLAYING", 20, 20, 24, DARKGREEN);
    DrawText("[Inputy do akcji] | P: Pause | M: Menu", 20, 52, 18, GRAY);

    DrawGrid(100,100);
    DrawGridShapes(100, 100);
    DrawGridBlocks(100, 100);
    DrawActiveBlock(100, 100);
    DrawUI(400, 200);


    if (IsKeyPressed(KEY_SPACE)) { // Odrzuć / Akceptuj
        queue.push({ EventType::Accept });
    }
    if (IsKeyPressed(KEY_P)) { //Pauza
        queue.push({ EventType::TogglePause });
    }
    if (IsKeyPressed(KEY_M)) { //Powrót do menu
        queue.push({ EventType::ReturnToMenu });
    }
    if (IsKeyPressed(KEY_A)) { //Ruch w lewo
        queue.push({ EventType::MoveLeft });
    }
    if (IsKeyPressed(KEY_D)) { //Ruch w prawo 
        queue.push({ EventType::MoveRight});
    }
    if (IsKeyPressed(KEY_Q)) { //Obrót w lewo
        queue.push({ EventType::RotateLeft });
    }
    if (IsKeyPressed(KEY_E)) { //Obrót w prawo
        queue.push({ EventType::RotateRight });
    }
    if (IsKeyPressed(KEY_W)) { //Przewrót w poziomie
        queue.push({ EventType::FlipHorizontal });
    }
    if (IsKeyPressed(KEY_S)) { //Przewrót w pionie
        queue.push({ EventType::FlipVertical });
    }
    if (IsKeyPressed(KEY_C)) { //Przesunięcie w dół?
        queue.push({ EventType::MoveDown });
    }
}

void Visualiser::DrawGrid(int offsetX, int offsetY)
{
    int cellSize = 32;
    Color green = { 44, 255, 127, 255 };
    Color black = { 50, 50, 50, 255 };
    for (int row = 0; row < snapshot.grid_height; row++) {
        for (int column = 0; column < snapshot.grid_width; column++) {
            int cellValue = snapshot.grid[row][column];
            if (cellValue == 0) {
                DrawRectangle(column * cellSize + 1 + offsetX, (row + 4) * cellSize + 1 + offsetY, cellSize - 1, cellSize - 1, black);
            }
        }
    }
}

void Visualiser::DrawGridShapes(int offsetX, int offsetY)
{

    Color shapeColors[5] = { RED, GREEN, YELLOW, BLUE, PURPLE };
    int cellSize = 32;
    for (int row = 0; row < snapshot.grid_height; row++) {
        for (int column = 0; column < snapshot.grid_width; column++) {
            int cellValue = snapshot.ramp_grid[row][column];

            if (cellValue != 0) {
                if (snapshot.round == 3) {
                    DrawEllipse(column * cellSize + 1 + cellSize / 2 + offsetX, (row + 4) * cellSize + 1 + cellSize / 2 + offsetY, 8, 8, shapeColors[cellValue]);
                }
                else {
                    DrawText(TextFormat("%d", cellValue), column * cellSize + 16 + offsetX, (row + 4) * cellSize + 16 + offsetY, 16, RAYWHITE);
                }
            }
        }
    }
}

void Visualiser::DrawGridBlocks(int offsetX, int offsetY)
{
    int cellSize = 32;
    for (int row = 0; row < snapshot.grid_height; row++) {
        for (int column = 0; column < snapshot.grid_width; column++) {
            int cellValue = snapshot.grid[row][column];
            if (cellValue != 0) {
                DrawRectangle(column * cellSize + 1 + offsetX, (row + 4) * cellSize + 1 + offsetY, cellSize - 1, cellSize - 1, blockColors[cellValue-1]);
            }
        }
    }
}

void Visualiser::DrawActiveBlock(int offsetX, int offsetY)
{
    Color green = { 44, 255, 127, 255 };
    std::vector<BlockSquarePosition> tiles = snapshot.currentBlockTiles;
    int columnOffset = snapshot.currentBlockColumnOffset;
    int rowOffset = snapshot.currentBlockRowOffset;


    for (BlockSquarePosition item : tiles) {
        DrawRectangle((item.y+columnOffset) * 32 + 1 + offsetX, (item.x+rowOffset) * 32 + 1 + offsetY, 32 - 1, 32 - 1, green);
    }
}

void Visualiser::DrawUI(int offsetX, int offsetY)
{
    DrawText(TextFormat("Round: %d", snapshot.round+1), offsetX, offsetY, 24, BLACK);
    DrawText(TextFormat("Score: %d", snapshot.roundScore), offsetX, 40 + offsetY, 24, BLACK);
    DrawText(TextFormat("Total: %d", snapshot.totalScore), offsetX, 80 + offsetY, 24, BLACK);
    DrawText(TextFormat("Blocks: %d", snapshot.blocksLeft), offsetX, 120 + offsetY, 24, BLACK);
}

//Some draw rect function for drawing squares belonging to blocks
