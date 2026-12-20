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

void Environment::Step() {
    world[agentPosY][agentPosX] = CellStatus::Empty;

    agent.Update(IndexState);

    agentPosX = agent.GetAgentPosX();
    agentPosY = agent.GetAgentPosY();

    world[agentPosY][agentPosX] = CellStatus::Agent;
    ++steps;
}

void Environment::SetIndexState() {
    dX = foodPosX - agentPosX;
    dY = foodPosY - agentPosY;

    sX = dX + MAX_OFFSET;
    sY = dY + MAX_OFFSET;

    IndexState = sX * AXIS_STATE_COUNT + sY;
}

void Environment::Restart() {
    if (agentPosX == foodPosX && agentPosY == foodPosY || steps >= MAX_STEPS) {
        RespawnFood();
        agent.Respawn();
        steps = 0;
    }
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
    std::cout << "dX = " << dX << "\n";
    std::cout << "dY = " << dY << "\n";
    std::cout << "sX = " << sX << "\n";
    std::cout << "sY = " << sY << "\n";
    std::cout << "IndexState = " << IndexState << "\n";
    std::cout << "steps = " << steps << "\n";
    std::cout << "\n";
}

void Environment::Update() {
    Restart();
    SetIndexState();
    Step();
}

