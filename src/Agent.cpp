//
// Created by ali on 11/30/26.
//

#include "Agent.h"

Agent::Agent() : gen(rd()),  QTable(TOTAL_STATES)  {
    Respawn();
}


void Agent::Respawn() {
    std::uniform_int_distribution<> randPosX(0, MAX_OFFSET);
    std::uniform_int_distribution<> randPosY(0, MAX_OFFSET);

    posX = randPosX(gen);
    posY = randPosY(gen);
}

void Agent::Update() {
    std::uniform_int_distribution<> randDir(0, static_cast<int>(Directions::Left));

    auto dir = static_cast<Directions>(randDir(gen));

    if (dir == Directions::Up && posY > 0) --posY;
    if (dir == Directions::Right && posX < MAX_OFFSET) ++posX;
    if (dir == Directions::Down && posY < MAX_OFFSET) ++posY;
    if (dir == Directions::Left && posX > 0) --posX;
}
