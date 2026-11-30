//
// Created by ali on 11/27/26.
//

#pragma once
#include "raylib.h"
#include "Environment.h"

class Renderer {
private:
    int cols, rows;
    static constexpr int CELL_SIZE = 50;
    static constexpr int HUD_HEIGHT = 50;

    Environment environment;
public:
    Renderer(int width, int height, const char* title);
    ~Renderer();

    static void DrawGrid2D(int startX, int startY, int cols, int rows, int cellSize, Color color);

    void Run();
};
