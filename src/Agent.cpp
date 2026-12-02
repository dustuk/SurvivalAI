//
// Created by ali on 11/30/26.
//

#include "Agent.h"
#include "Environment.h"


Agent::Agent() : gen(rd()) {
    std::uniform_int_distribution<> randPosX(0, Environment::WORLD_SIZE - 1);
    std::uniform_int_distribution<> randPosY(0, Environment::WORLD_SIZE - 1);

    posX = randPosX(gen);
    posY = randPosY(gen);
}
