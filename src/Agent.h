//
// Created by ali on 11/30/26.
//

#pragma once
#include <random>
#include <array>
#include <vector>
#include "Config.h"


class Agent {
private:
    std::random_device rd;
    std::mt19937 gen;

    static constexpr float ALPHA = 0.1f;
    static constexpr float GAMMA = 0.9f;
    float epsilon = 1.0f;
    static constexpr float EPSILON_DECAY = 0.999f;
    static constexpr float MIN_EPSILON = 0.05f;

    std::vector<std::array<float, NUM_ACTIONS>> QTable;

    int posX{}, posY{};

    enum class Directions {
        Up,
        Right,
        Down,
        Left
    };

public:
    Agent();

    [[nodiscard]] int GetAgentPosX() const {return posX;}

    [[nodiscard]] int GetAgentPosY() const {return posY;}

    Directions RandomDirection();
    [[nodiscard]] Directions BestDirection(int state) const;
    Directions ChooseAction(int state);

    void Respawn();
    void Update(int state);
};
