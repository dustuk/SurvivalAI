//
// Created by ali on 11/30/26.
//

#include "Agent.h"

Agent::Agent() : gen(rd()),  QTable(TOTAL_STATES)  {}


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

}

void Agent::UpdateQTable(int oldState, Directions action, float reward, int nextState, bool done) {
    float maxNextQ = 0.0f;
    if (!done) {
        int bestActionIndex = static_cast<int>(BestDirection(nextState));
        maxNextQ = QTable[nextState][bestActionIndex];
    }

    int actionIndex = static_cast<int>(action);
    QTable[oldState][actionIndex] += ALPHA * (reward + GAMMA * maxNextQ - QTable[oldState][actionIndex]);

    if (done) {
        epsilon *= EPSILON_DECAY;
        if (epsilon < MIN_EPSILON) {
            epsilon = MIN_EPSILON;
        }
    }
}
