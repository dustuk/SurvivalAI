//
// Created by ali on 12/20/26.
//

#pragma once

static constexpr int WORLD_SIZE = 14;
static constexpr int MAX_OFFSET = WORLD_SIZE - 1;

static constexpr int AXIS_STATE_COUNT = (2 * MAX_OFFSET) + 1;
static constexpr int TOTAL_STATES = AXIS_STATE_COUNT * AXIS_STATE_COUNT;
static constexpr int NUM_ACTIONS = 4;

