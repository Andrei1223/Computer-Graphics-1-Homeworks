#pragma once

#include <string>
#include <vector>
#include <utility>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"
#include "Constants.h"
#include "Projectile.h"

typedef std::pair<float, float> point;

// define the terrain class for creating and managing terrain behavior
class Teren {

public:
    Teren();
    Teren(float width, float height, float distance, float epsilon);
    ~Teren();

    // function to generate the height map array for terrain
    void generate_map_array();

    // function to get two points that contain a specific x-coordinate
    std::pair<point, point> get_consecutive_points(float x);

    // function to retrieve the height map
    std::vector<point> get_height_map();

    // function to create the terrain animation
    bool make_animation(float delta_time);

    // function to manage the impact of a projectile on the terrain
    void projectile_hit(point p, Projectile projectile, bool deforming_projectile);

    // function to check if particles have collided with terrain
    void check_particle_collision();

    // public member to set the smoothing factor for the terrain
    float smoothing_factor;

    // boolean flag to enable or disable animation
    bool animation;

    // vector to store projectiles in the form of particles
    std::vector<Projectile> particles;

private:
    // vector to store height points of the terrain
    std::vector<point> height_map;

    // precision level for the number of points in the height map
    int map_precision;

    // variables to define the dimensions of the terrain
    float step, width, height;

    // variables for the animation properties of the terrain
    float distance, epsilon;

    // function to generate the terrain height based on a mathematical function
    float function_generate_map(float x);

    // function to add particles after a projectile impacts the terrain
    void add_particles(point circle_center, Projectile projectile);
};
