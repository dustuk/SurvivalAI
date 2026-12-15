//
// Created by ali on 11/30/26.
//

#include "Environment.h"
#include <iostream>

Environment::Environment() : gen(rd()) {
    std::uniform_int_distribution<> randPosX(0, WORLD_SIZE - 1);
    std::uniform_int_distribution<> randPosY(0, WORLD_SIZE - 1);

    for (auto& row : world) {
        row.fill(CellStatus::Empty);
    }

    for (int i = 0; i < AMOUNT_OF_FOOD; i++) {
        int x, y;

        do {
                x = randPosX(gen);
                y = randPosY(gen);
        } while (world[y][x] != CellStatus::Empty);

        world[y][x] = CellStatus::Food;

    }
}


void Environment::print() const {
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
    std::cout << "\n";
}

void Environment::Update() {
    world[agentPosY][agentPosX] = CellStatus::Empty;

    agent.Update();

    agentPosX = agent.GetAgentPosX();
    agentPosY = agent.GetAgentPosY();

    world[agentPosY][agentPosX] = CellStatus::Agent;

}

