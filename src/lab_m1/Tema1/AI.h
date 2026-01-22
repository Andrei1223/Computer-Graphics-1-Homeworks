#pragma once

#include <string>
#include <vector>
#include <utility>
#include <chrono>
#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include "Projectile.h"
#include "Constants.h"
#include "Tanc.h"

typedef std::pair<float, float> point;


class AI {

public:
    AI();
    AI(Constants::LevelDifficulty level_difficulty, Teren terrain);
    ~AI();

    // function to remove enemy tanks with zero health
    int remove_dead_tanks();

    // function to add the next tank to the active enemies
    void next_tank();

    // main AI logic function to manage enemy tank actions based on player tank and terrain
    void ai_logic(Teren terrain, Tanc player_tank, float deltaTime);

    // vector to store active enemy tanks
    std::vector<Tanc> enemies;

private:
    // difficulty level of AI
    Constants::LevelDifficulty level_difficulty;

    // tank types based on difficulty
    std::vector<Constants::TankType> types;

    // initial x and y coordinates for tank placement
    float initial_width, initial_height;

    // counter for adding new tanks
    int contor;

    // function to move enemy tank toward player until within range
    bool move_until_in_range(Teren terrain, Tanc player_tank, Tanc &enemy, float deltaTime);
};
