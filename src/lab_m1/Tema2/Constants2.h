#pragma once

#include <glm/glm.hpp>

#include "components/simple_scene.h"


class Constants2 {

public:
    static constexpr float THIRD_PERSON_DISTANCE = 4.0f;
    static constexpr float EPSILON = 0.001f;

    static constexpr float GAME_RESTART_RACE_DELAY = 0.7f;

    static constexpr float MINIMAP_DRONE_SCALE = 2.5f;

    static constexpr float DELTA_TIME = 0.025f;

    /*
        constants used when generating the terrain
    */
    static constexpr int MAP_NUM_TREES = 20;
    static constexpr int MAP_NUM_HOUSES = 3;

    // number of gates the drone has to pass trough in order to finish the race
    static constexpr int MAP_NUM_GATES = 4;
    static constexpr float MAP_LENGTH = 100;

    static constexpr float MAP_NUM_SQUARES_ROW = 400;
    static constexpr float MAP_SQUARE_LENGTH = MAP_LENGTH / MAP_NUM_SQUARES_ROW;

    static constexpr float MAP_X = - MAP_LENGTH / 2;
    static constexpr float MAP_Y = 0;
    static constexpr float MAP_Z = - MAP_LENGTH / 2;

    static const glm::vec3 MAP_SKY_COLOR;

    /*
        constants used when generating the trees
    */
    static const glm::vec3 TREE_BASE_COLOR;
    static const glm::vec3 TREE_TOP_COLOR;
    static constexpr float TREE_MAX_WIDTH = 0.1f * MAP_LENGTH;
    static constexpr float TREE_MAX_HEIGHT = 0.30f * MAP_LENGTH;
    static constexpr float TREE_BASE_HEIGHT_RATION = 0.3f;
    static constexpr float TREE_BASE_HEIGHT = TREE_BASE_HEIGHT_RATION;
    static constexpr float TREE_BASE_RADIUS = 1 / 13.0f;
    static constexpr float TREE_CONE_NUMBER = 4;

    /*
        constants used when generating the houses
    */
    static constexpr float HOUSE_MAX_WIDTH = 0.15f * MAP_LENGTH;
    static constexpr float HOUSE_MAX_HEIGHT = 0.17f * MAP_LENGTH;

    static constexpr float HOUSE_PROCENT_OZ = 0.7f;

    static constexpr float HOUSE_BASE_HEIGHT = 0.6f;


    static const glm::vec3 HOUSE_BASE_COLOR;
    static const glm::vec3 HOUSE_TOP_COLOR;

    /*
        constants used by the drone
    */
    static constexpr float DRONE_RADIUS = 1.0f / 2;
    static constexpr float DRONE_PROPELLER_SPEED = 7.0f;
    static const glm::vec3 DRONE_PROPELLER_SCALE;

    static constexpr float DRONE_MAX_ANGLE = RADIANS(15.0f);

    static constexpr float DRONE_THRUST_SPEED = 3.0f;

    static constexpr float DRONE_MAX_THRUST = 10.0f;

    static const glm::vec3 DRONE_COLOR;
    static const glm::vec3 DRONE_OTHER_COLOR;
    static const glm::vec3 DRONE_STARTING_POSITION;

    static const glm::vec3 MAX_POS_NUMBER;


    /*
        constants used by the terrain
    */
    static constexpr float GRAVITY = 15.0f;

    /*
        constants used by gates
    */
    static constexpr float GATE_LENGTH_OY = 7.0f;
    static constexpr float GATE_LENGTH_OX = 3.5f;
    static constexpr float GATE_LENGTH_OZ = 0.3f;

    static constexpr float GATE_MIDDLE_HEIGHT = GATE_LENGTH_OY * 0.57f;

    static const glm::vec3 GATE_NORMAL_COLOR, GATE_NEXT_COLOR;
};
