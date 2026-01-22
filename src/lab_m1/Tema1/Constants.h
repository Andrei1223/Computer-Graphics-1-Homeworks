#pragma once

#include <cmath>
#include <GLFW/glfw3.h>

class Constants {
public:

    static inline float SCREEN_WIDTH;
    static inline float SCREEN_HEIGHT;

    static constexpr bool initial_animation = true;

    /*
        constants used for the generation of the terrain
    */

    // max height distance between 2 consecutive prieces
    static constexpr float FIELD_MAX_DISTANCE = 15;

    // height correction epsilon
    static constexpr float FIELD_EPSILON = 10;

    // smoothing factor used for the initial terrain animation
    static constexpr float FIELD_SMOOTHING_FACTOR = 20;

    // user to aproximate the collision between a projectile and the field
    static constexpr float COLLISION_ERR = 0.001f;


    /*
        constants used by tanks
    */

    #define TANK_VELOCITY(x) ((x) / 7.0f)
    #define TANK_WIDTH(x) ((x) * 0.04f)
    #define TANK_HEIGHT(x) ((x) * 0.03f)
    #define BARREL_WIDTH(x) ((x) * 0.65f)
    #define BARREL_HEIGHT(x) ((x) * 0.3f)

    // pass the tank height
    #define HEALTH_BAR_Y(x) ((x) * 1.9f)

    // pass the tank width
    #define HEALTH_BAR_WIDTH(x) ((x) * 0.8f)

    // pass the tank height
    #define HEALTH_BAR_HEIGHT(x) ((x) * 0.3f)

    // define the tank colors

    static const glm::vec3 NORMAL_UPPER_COLOR;
    static const glm::vec3 NORMAL_LOWER_COLOR;

    static const glm::vec3 OP_UPPER_COLOR;
    static const glm::vec3 OP_LOWER_COLOR;

    static const glm::vec3 SUPEROP_UPPER_COLOR;
    static const glm::vec3 SUPEROP_LOWER_COLOR;

    // this types are passed as an argument when creating a tank and determine the traits of the tank
    enum TankType {
        Normal,
        OP,
        SuperOP
    };

    /*
        Normal tank: has only the HighExplosive projectiles and 5 smoke projectiles
        OP tank: has HighExplosive and ArmourPiercing projectiles and 10 smoke projectiles
        SuperOP tank: has all projectiles (unlimited smokes)
    */

    // define fire cooldowns in seconds
    static constexpr float NORMAL_FIRE_RATE = 1;
    static constexpr float OP_FIRE_RATE = 0.55f;
    static constexpr float SUPEROP_FIRE_RATE = 0.35f;

    // define health
    static constexpr int NORMAL_HEALTH = 5;
    static constexpr int OP_HEALTH = 8;
    static constexpr int SUPEROP_HEALTH = 13;

    // the inital angle of the tank barrel (initial value is 25 degerees)
    static constexpr float TANK_BARREL_ANGLE = 25.0f * 3.14159265358979323846 / 180.0f;

    // the total time of the firing animation
    static constexpr float MAX_FIRE_ANIMATION_TIME = 0.2f;

    /*
        constants used by projectiles
    */

    // pass the windth of the screen
    #define PROJECTILE_TARJETORY_POINTS(x) ((x) * 0.2f)

    // pass the height of the screen
    #define PROJECTILE_VELOCITY(y) ((y) * 0.125f)

    // pass the windth of the screen
    #define GRAVITY(x) ((x) * 0.0138f)

    // x is the width of the tank and y a given number based on the projectile type (returned by the convert_type_to_float() method)
    #define PROJECTILE_RADIUS(x, a) ((x) * a)

    //  y is the height of the screen
    #define PROJECTILE_TRAJECTORY_HEIGHT(y) ((y) * 0.00347f)

    enum ProjectileType {
        HighExplosive,
        ArmourPiercing,
        AntiTank,
        AddTerrain, // adds terrain
        Particle // this is not a real projectile
    };

    // define projectile explosion radius based on the radius of the projectile
    #define HIGHEXPLOSIVE_RADIUS(x) ((x) * 2.6f)
    #define ARMOURPIERCING_RADIUS(x) ((x) * 2.05f)
    #define ANTITANK_RADIUS(x) ((x) * 2.1f)
    #define ADDTERRAIN_RADIUS(x) ((x) * 2.5f)

    // define projectile damage
    static constexpr int HIGHEXPLOSIVE_DAMAGE = 1;
    static constexpr int ARMOURPIERCING_DAMAGE = 2;
    static constexpr int ANTITANK_DAMAGE = 3;
    static constexpr int ADDTERRAIN_DAMAGE = 0;

    // define projectile color
    static const glm::vec3 projectile_HE_color;
    static const glm::vec3 projectile_AP_color;
    static const glm::vec3 projectile_AD_color;
    static const glm::vec3 projectile_AT_color;

    // define constant for changing the projectile type
    static constexpr float CHANGE_TYPE_COOLDOWN = 0.4f;


    /*
        constants used by the level
    */

    enum LevelDifficulty {
        EASY,
        MEDIUM,
        HARD
    };

    static constexpr int NUM_PARTICLES = 30;

    /*

        EASY : the player has the SuperOP tank and all the enemies are Normal difficulty
        and the 5th tank is OP

    */


};
