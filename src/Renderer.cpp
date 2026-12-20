//
// Created by ali on 11/27/26.
//

#include "Renderer.h"

Renderer::Renderer(int width, int height, const char *title) : cols(width/CELL_SIZE), rows(height/CELL_SIZE) {
    InitWindow(width, height + HUD_HEIGHT, title);
    SetTargetFPS(60);
}

Renderer::~Renderer() {
    CloseWindow();
}

void Renderer::DrawFood() {
    for (int x = 0; x < environment.GetWorld().size(); x++) {
        for (int y = 0; y < environment.GetWorld().size(); y++) {
            if (environment.GetCellStatus(x, y) == Environment::CellStatus::Food) {
                foodPosX = x * CELL_SIZE + (CELL_SIZE/2);
                foodPosY = (y + 1) * CELL_SIZE + (CELL_SIZE/2);
                DrawCircle(foodPosX, foodPosY, FOOD_RADIUS, GREEN);
            }
        }
    }
}

void Renderer::DrawAgent() {
    for (int x = 0; x < environment.GetWorld().size(); x++) {
        for (int y = 0; y < environment.GetWorld().size(); y++) {
            if (environment.GetCellStatus(x, y) == Environment::CellStatus::Agent) {
                agentPosX = x * CELL_SIZE;
                agentPosY = (y + 1) * CELL_SIZE;
                DrawRectangle(agentPosX, agentPosY, AGENT_WIDTH, AGENT_HEIGHT, BLUE);
            }
        }
    }
}

void Renderer::DrawGrid2D(int startX, int startY, int cols, int rows, int cellSize, Color color) {
    for (int i = 0; i <= rows; i++)
        DrawLine(startX, startY + i * cellSize, startX + cols * cellSize, startY + i * cellSize, color);

    for (int i = 0; i <= cols; i++)
        DrawLine(startX + i * cellSize, startY, startX + i * cellSize, startY + rows * cellSize, color);
}

void Renderer::TogglePrinting() {
    if (IsKeyPressed(KEY_P)) {
        if (isPrinting) {
            isPrinting = false;
        } else {
            isPrinting = true;
        }
    }

    if (isPrinting) {
        environment.Print();
    }
}

void Renderer::DrawDebuggingInfo() {
    DrawText(TextFormat("Epsilon: %.2f", environment.GetEpsilon()), 5, 10, 30, YELLOW);
    DrawText(TextFormat("Wins: %i", environment.GetWins()), 200, 10, 30, YELLOW);
    DrawText(TextFormat("Gens: %i", environment.GetGens()), 400, 10, 30, YELLOW);
}

void Renderer::Run() {
    while (!WindowShouldClose()) {
        environment.Update();
        TogglePrinting();
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawGrid2D(0, HUD_HEIGHT, cols, rows, CELL_SIZE, GRAY);
        DrawFood();
        DrawDebuggingInfo();
        DrawAgent();
        EndDrawing();
    }
}

