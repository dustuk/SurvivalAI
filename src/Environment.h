//
// Created by ali on 11/30/26.
//

#pragma once
#include <array>
#include <random>

class Environment {
public:
    enum class CellStatus {
        Empty,
        Food,
        Agent
    };
private:
    std::random_device rd;
    std::mt19937 gen;

    static constexpr int AMOUNT_OF_FOOD = 50;
    static constexpr int WORLD_SIZE = 14;

    std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE> world{};

public:
    Environment();

    [[nodiscard]] const std::array<std::array<CellStatus, WORLD_SIZE>, WORLD_SIZE>& GetWorld() const {return world;}

    [[nodiscard]] CellStatus GetCellStatus(int x, int y) const {return world[y][x];}

    void print() const;
};
