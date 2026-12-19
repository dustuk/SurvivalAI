//
// Created by ali on 11/30/26.
//

#pragma once
#include <array>
#include <random>
#include "Agent.h"
#include "Config.h"

class Environment {
public:
    enum class CellStatus {
        Empty,
        Food,
        Agent
    };
private:
    std::random_device rd;
    std::mt19937 gen;

    static constexpr int MAX_STEPS = 30;

    std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE> world{};

    int agentPosX{}, agentPosY{};
    int foodPosX{}, foodPosY{};
    int dX{}, dY{};
    int sX{}, sY{};

    int IndexState{};
    int steps{};

    Agent agent;
public:
    Environment();

    [[nodiscard]] const std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE>& GetWorld() const {return world;}
    [[nodiscard]] CellStatus GetCellStatus(int x, int y) const {return world[y][x];}

    void RespawnFood();
    void Step();

    void SetIndexState();

    void Restart();

    void Print() const;

    void Update();
};
