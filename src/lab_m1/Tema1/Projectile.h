#pragma once


#include <string>
#include <vector>
#include <utility>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"
#include "Constants.h"

typedef std::pair<float, float> point;

class Projectile {
public:
	Projectile();
	// pass the coords of the projectile the velocity and the angle 
	Projectile(float x, float y, float velocity, float initial_angle, Constants::ProjectileType type, float radius);
	~Projectile();

	float get_x();
	float get_y();

	float get_velocity();

	int get_damage();
	float get_projectile_radius();
	float get_explosion_radius();
	
	float get_projection_y();

	Constants::ProjectileType get_type();

	void move(float delta_time);

	bool is_collision(point A, point B);

	static float convert_type_to_float(Constants::ProjectileType type);

	static std::string convert_type_to_string(Constants::ProjectileType type);

	// method that returns the projectile velocity based on the type
	static float get_velocity_by_type(Constants::ProjectileType type);

	float vx, vy;
private:
	float velocity, x, y;
	float projection_y;
	float projectile_radius;
	float gravity;

	Constants::ProjectileType type;

	float explosion_radius;
	int damage;

	float projection_function(float a, float b, float t);

	void parse_projectile_types();
};