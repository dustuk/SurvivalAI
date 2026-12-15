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

void Agent::Update() {
    std::uniform_int_distribution<> randDir(0, static_cast<int>(Directions::Left));

    auto dir = static_cast<Directions>(randDir(gen));

    if (dir == Directions::Up && posY > 0) --posY;
    if (dir == Directions::Right && posX < Environment::WORLD_SIZE - 1) ++posX;
    if (dir == Directions::Down && posY < Environment::WORLD_SIZE - 1) ++posY;
    if (dir == Directions::Left && posX > 0) --posX;
}
