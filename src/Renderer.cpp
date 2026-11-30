//
// Created by ali on 11/27/26.
//

#include "Renderer.h"
#include <iostream>

Renderer::Renderer(int width, int height, const char *title) : cols(width/CELL_SIZE), rows(height/CELL_SIZE) {
    InitWindow(width, height + HUD_HEIGHT, title);
    SetTargetFPS(60);

}

Renderer::~Renderer() {
    CloseWindow();
}

void Renderer::DrawGrid2D(int startX, int startY, int cols, int rows, int cellSize, Color color) {
    for (int i = 0; i <= rows; i++)
        DrawLine(startX, startY + i * cellSize, startX + cols * cellSize, startY + i * cellSize, color);

    for (int i = 0; i <= cols; i++)
        DrawLine(startX + i * cellSize, startY, startX + i * cellSize, startY + rows * cellSize, color);
}

void Renderer::Run() {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawGrid2D(0, HUD_HEIGHT, cols, rows, CELL_SIZE, GRAY);
        EndDrawing();
    }
}

