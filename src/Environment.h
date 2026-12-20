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
    static constexpr float REWARD_FOOD = 100.0f;
    static constexpr float REWARD_STEP = -1.0f;
    static constexpr float REWARD_TIMEOUT = -100.0f;

    std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE> world{};

    int agentPosX{}, agentPosY{};
    int foodPosX{}, foodPosY{};

    int nextState{}, oldState{};

    int steps{};
    int gens{};
    int wins{};

    Agent::Directions action{};

    Agent agent;
public:
    Environment();

    [[nodiscard]] const std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE>& GetWorld() const {return world;}
    [[nodiscard]] CellStatus GetCellStatus(int x, int y) const {return world[y][x];}

    void RespawnFood();
    void RespawnAgent();
    void Step(int state);

    [[nodiscard]] int GetGens() const {return gens;}
    [[nodiscard]] int GetWins() const {return wins;}
    [[nodiscard]] float GetEpsilon() const {return agent.GetEpsilon();}

    int GetIndexState();

    void Restart();

    void Print() const;

    void Update();
};
