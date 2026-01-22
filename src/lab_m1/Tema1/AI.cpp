#include "lab_m1/Tema1/AI.h"

#include <vector>
#include <utility>
#include <iostream>

#include "core/engine.h"
#include "utils/glm_utils.h"

#include "lab_m1/Tema1/Square.h"

using namespace std;

AI::AI() {}

AI::AI(Constants::LevelDifficulty level_difficulty, Teren terrain)
{
    this->contor = 0;
    this->level_difficulty = level_difficulty;
    this->initial_width = Constants::SCREEN_WIDTH * 0.95f;

    // find initial height by getting consecutive points from terrain
    auto pair = terrain.get_consecutive_points(this->initial_width);
    this->initial_height = pair.first.second;

    // set tank types based on difficulty level
    switch (level_difficulty) {
    case Constants::EASY:
        types.push_back(Constants::Normal);
        types.push_back(Constants::OP);
        break;

    case Constants::MEDIUM:
        types.push_back(Constants::OP);
        types.push_back(Constants::SuperOP);
        break;

    case Constants::HARD:
        types.push_back(Constants::SuperOP);
        types.push_back(Constants::SuperOP);
        break;
    default:
        cout << "ERROR\n";
        break;
    }
}

AI::~AI() {}

// function defining AI logic for moving and shooting based on terrain and player tank position
void AI::ai_logic(Teren terrain, Tanc player_tank, float deltaTime)
{
    // do nothing if terrain animation is ongoing
    if (terrain.animation)
        return;

    bool is_in_range = false;

    // for each enemy tank
    for (Tanc &tank : enemies) {
        // move the enemy tank until it is in range of the player tank
        is_in_range = move_until_in_range(terrain, player_tank, tank, deltaTime);

        // if in range, generate a projectile to target the player tank
        if (is_in_range) {
            pair<point, point> pair;

            // get the terrain points for the tank's position
            pair = terrain.get_consecutive_points(tank.get_x());

            // create and fire a projectile from the tank
            auto projectile = tank.create_projectile(pair.first, pair.second);

            // shoot only if the tank cooldown is ready
            tank.shoot(projectile);
        }
    }
}

// function to move enemy tank toward player tank until within shooting range
bool AI::move_until_in_range(Teren terrain, Tanc player_tank, Tanc &enemy, float deltaTime)
{
    float dx = enemy.get_velocity() * 0.5f, sign = 1;
    pair<point, point> pair;

    // check if enemy tank can generate a trajectory towards player
    auto trajectory_generated = enemy.generate_trajectory(terrain, player_tank.get_x(), player_tank.get_y());

    if (trajectory_generated) {
        return true;
    }

    // get terrain points for enemy tank's position
    pair = terrain.get_consecutive_points(enemy.get_x());

    // determine direction of movement based on player tank position
    if (player_tank.get_x() < enemy.get_x()) {
        sign = -1;
    } else {
        sign = 1;
    }

    // move enemy tank along x-axis towards player tank
    enemy.move_x(sign * deltaTime * dx, pair.first, pair.second);

    // update enemy tank's y-position based on terrain
    enemy.move_y(pair.first, pair.second);

    return false;
}

// function to remove enemy tanks with zero health from active enemy array
int AI::remove_dead_tanks()
{
    int add_health = 0;
    vector<int> indexes;
    for (int i = 0; i < enemies.size(); i++) {
        // check if enemy tank has zero health
        if (enemies[i].get_health_procent() <= 0) {
            add_health += enemies[i].get_total_health();
            indexes.push_back(i);
        }
    }

    // remove each dead tank from the back to prevent index shifting
    for (auto it = indexes.rbegin(); it != indexes.rend(); ++it) {
        enemies.erase(enemies.begin() + *it);
    }

    // add a new tank for each removed tank
    for (int i : indexes) {
        next_tank();
    }

    return add_health / 2;
}

// function to add the next tank to the enemy array
void AI::next_tank()
{
    contor++;

    Tanc tank;

    // determine tank type based on the counter
    if (contor % 5 == 0) {
        tank = Tanc(initial_width, initial_height, TANK_VELOCITY(Constants::SCREEN_WIDTH), types[1], true);
        tank.compute_collision_params(TANK_WIDTH(Constants::SCREEN_WIDTH), TANK_HEIGHT(Constants::SCREEN_HEIGHT));
        enemies.push_back(tank);
    } else {
        tank = Tanc(initial_width, initial_height, TANK_VELOCITY(Constants::SCREEN_WIDTH), types[0], true);
        tank.compute_collision_params(TANK_WIDTH(Constants::SCREEN_WIDTH), TANK_HEIGHT(Constants::SCREEN_HEIGHT));
        enemies.push_back(tank);
    }
}
