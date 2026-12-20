//
// Created by ali on 11/30/26.
//

#include "Agent.h"

Agent::Agent() : gen(rd()),  QTable(TOTAL_STATES)  {
    Respawn();
}


Agent::Directions Agent::RandomDirection() {
    std::uniform_int_distribution<> randDir(0, static_cast<int>(Directions::Left));

    auto dir = static_cast<Directions>(randDir(gen));
    return dir;
}

Agent::Directions Agent::BestDirection(int state) const {
    int LargestValuePos = 0;
    float largestValue = QTable[state][0];
    for (int i = 1; i < QTable[state].size(); ++i) {
        if (QTable[state][i] > largestValue) {
            largestValue = QTable[state][i];
            LargestValuePos = i;
        }
    }

    return static_cast<Directions>(LargestValuePos);
}

Agent::Directions Agent::ChooseAction(int state) {
    std::uniform_real_distribution<float> rand(0.0f, 1.0f);
    if (rand(gen) < epsilon) {
        return RandomDirection();
    } else {
        return BestDirection(state);
    }
}

void Agent::Respawn() {
    std::uniform_int_distribution<> randPosX(0, MAX_OFFSET);
    std::uniform_int_distribution<> randPosY(0, MAX_OFFSET);

    posX = randPosX(gen);
    posY = randPosY(gen);
}

void Agent::Update(int state) {
    auto dir = ChooseAction(state);

    if (dir == Directions::Up && posY > 0) --posY;
    if (dir == Directions::Right && posX < MAX_OFFSET) ++posX;
    if (dir == Directions::Down && posY < MAX_OFFSET) ++posY;
    if (dir == Directions::Left && posX > 0) --posX;
}
