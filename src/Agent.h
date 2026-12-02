//
// Created by ali on 11/30/26.
//

#pragma once
#include <random>

class Agent {
private:
    std::random_device rd;
    std::mt19937 gen;

    int posX{}, posY{};
public:
    Agent();

    [[nodiscard]] int GetAgentPosX() const {return posX;}
    [[nodiscard]] int GetAgentPosY() const {return posY;}
};
