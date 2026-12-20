//
// Created by ali on 11/30/26.
//

#include "Environment.h"
#include <iostream>

Environment::Environment() : gen(rd()){
    for (auto& row : world) {
        row.fill(CellStatus::Empty);
    }

    RespawnFood();
    RespawnAgent();
}

void Environment::RespawnFood() {
    std::uniform_int_distribution<> randPosY(0, MAX_OFFSET);
    std::uniform_int_distribution<> randPosX(0, MAX_OFFSET);

    world[foodPosY][foodPosX] = CellStatus::Empty;

    do {
        foodPosX = randPosX(gen);
        foodPosY = randPosY(gen);
    } while (world[foodPosY][foodPosX] != CellStatus::Empty);

    world[foodPosY][foodPosX] = CellStatus::Food;
}

void Environment::RespawnAgent() {
    world[agentPosY][agentPosX] = CellStatus::Empty;
    std::uniform_int_distribution<> randPosX(0, MAX_OFFSET);
    std::uniform_int_distribution<> randPosY(0, MAX_OFFSET);

    agentPosX = randPosX(gen);
    agentPosY = randPosY(gen);
}

void Environment::Step(int state) {
    world[agentPosY][agentPosX] = CellStatus::Empty;

    action = agent.ChooseAction(state);

    if (action == Agent::Directions::Up && agentPosY > 0) --agentPosY;
    if (action == Agent::Directions::Right && agentPosX < MAX_OFFSET) ++agentPosX;
    if (action == Agent::Directions::Down && agentPosY < MAX_OFFSET) ++agentPosY;
    if (action == Agent::Directions::Left && agentPosX > 0) --agentPosX;

    world[agentPosY][agentPosX] = CellStatus::Agent;
    ++steps;
}

int Environment::GetIndexState() {
    int dX = foodPosX - agentPosX;
    int dY = foodPosY - agentPosY;

    int sX = dX + MAX_OFFSET;
    int sY = dY + MAX_OFFSET;

    return sX * AXIS_STATE_COUNT + sY;
}

void Environment::Restart() {
    RespawnFood();
    RespawnAgent();
    steps = 0;
}

void Environment::Print() const {
    for (const auto& row : world) {
        for (const auto& cell : row) {
            switch (cell) {
                case CellStatus::Empty:
                    std::cout << "0 ";
                    break;

                case CellStatus::Food:
                    std::cout << "1 ";
                    break;

                case CellStatus::Agent:
                    std::cout << "A ";
                    break;
            }
        }
        std::cout << '\n';
    }
    std::cout << "gens: " << gens << "\n";
    std::cout << "steps: " << steps << "\n";
    std::cout << "epsilon: " << GetEpsilon() << "\n";
    std::cout << "wins: " << wins << "\n";
    std::cout << "\n";
}

void Environment::Update() {
    float reward = REWARD_STEP;
    bool done = false;

    oldState = GetIndexState();
    Step(oldState);
    nextState = GetIndexState();

    if (agentPosX == foodPosX && agentPosY == foodPosY) {
        reward = REWARD_FOOD;
        done = true;
        ++wins;
    } else if (steps >= MAX_STEPS) {
        reward = REWARD_TIMEOUT;
        done = true;
    }

    agent.UpdateQTable(oldState, action, reward, nextState, done);

    if (done) {
        Restart();
        ++gens;
    }

}

