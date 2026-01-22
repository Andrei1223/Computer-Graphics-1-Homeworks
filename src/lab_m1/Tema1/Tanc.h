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
#include "Teren.h"

typedef std::pair<float, float> point;

typedef std::chrono::high_resolution_clock high_res;


class Tanc {
public:
    Tanc();
    Tanc(float x, float y, float velocity, Constants::TankType type, bool inverted_barrel = false);
    ~Tanc();

    // methods that are used to compute the new x and y coords for the tank
    void move_x(float dx, point A, point B);
    void move_y(point A, point B);

    // getters for private variables
    float get_x();
    float get_y();
    float get_angle();
    float get_barrel_angle();
    float get_velocity();
    float get_height();
    float get_width();

    Projectile create_projectile(point A, point B);


    void increment_barrel_angle(float dt);
    point get_barrel_x_and_y(point A, point B);

    void shoot(Projectile p);

    // convert from TankType to string to load the mesh onto the screen
    static std::string convert_type_to_str(Constants::TankType t);

    void change_projectile_type();
    Constants::ProjectileType get_current_projectile_type();

    void take_damage(int damage);

    // compute collision area parameters(call after the width and height are set)
    void compute_collision_params(float width, float height);

    // method that returns the procent of health that the tank has
    float get_health_procent();

    int get_total_health();

    void add_health(int dx);

    bool get_is_enemy();

    // this method updates the field based on the collision with it
    void check_projectile_collision_field(Teren &t);

    // this method returns the array of enemy tanks with the health changed based on the one that was hit
    void check_projectile_collision_tank(std::vector<Tanc *> tancs);

    void update_fire_animation(float deltaTime);

    bool generate_trajectory(Teren t, float target_x, float target_y);

    float barrel_velocity;
    std::chrono::time_point<high_res> last_projectile_time = high_res::now();
    std::chrono::time_point<high_res> last_change_projectile_time = high_res::now();
    std::vector<Projectile> projectiles;

    std::vector<point> trajectory;

    float mouse_x, mouse_y;
    bool is_firing, is_enemy;

    std::string mesh_name;

private:
    float x, y, angle, barrel_angle, velocity;
    int total_health, current_health;
    float cooldown;

    float fire_animation_time = 0.0f;

    float width, height;
    Constants::TankType type;
    // array used to store all the different types of projectiles the tank can shoot and the ammount
    std::vector<std::pair<Constants::ProjectileType, int>> projectile_types;
    Constants::ProjectileType current_projectile;

    // array to store the created projectiles until the animation is complete
    std::vector<Projectile> waiting_projectiles;

    // check if the tank can shoot a projectile
    bool can_shoot();

    float calculate_required_angle(float x, float y, float x0, float y0, float v, float g);
    std::vector<float> findThetas(float x, float x0, float y, float y0, float v, float g);

    void compute_angle(point A, point B);

    bool projectile_collision(Projectile p);

    bool hits_target(float proj_x, float proj_y, float target_x, float target_y, float aux_angle);

    std::vector<float> calculate_barrel_angle(float proj_x, float proj_y, float target_x, float target_y);

    // method that assigns the health and the fire rate based on the tank type
    void parse_tank_types();
};

