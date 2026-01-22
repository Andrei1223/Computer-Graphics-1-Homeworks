#include "lab_m1/Tema1/Teren.h"

#include <vector>
#include <utility>
#include <iostream>
#include <iomanip>

#include "core/engine.h"
#include "utils/gl_utils.h"

#include "lab_m1/Tema1/Projectile.h"

using namespace std;

Projectile::Projectile()
{

}

Projectile::Projectile(float x, float y, float velocity, float initial_angle, Constants::ProjectileType type, float radius)
{
	//float radians = glm::radians(initial_angle);
	this->vx = glm::cos(initial_angle) * velocity;
	this->vy = glm::sin(initial_angle) * velocity;
	this->x = x;
	this->y = y;
	this->type = type;
	this->velocity = velocity;
	this->gravity = GRAVITY(Constants::SCREEN_HEIGHT);

	this->projectile_radius = radius;

	parse_projectile_types();
}

Projectile::~Projectile()
{

}

float Projectile::convert_type_to_float(Constants::ProjectileType type)
{
	switch (type) {
		case (Constants::HighExplosive):
			return 0.32f;
			break;
		case (Constants::ArmourPiercing):
			return 0.4f; 
			break;
		case (Constants::AntiTank):
			return 0.58f;
			break;
		case (Constants::AddTerrain):
			return 0.55f;
			break;
		case (Constants::Particle):
			return 0.4f;
			break;
		default:
			cout << "Shouldn't end up here!" << "\n";
			break;
	}
}

void Projectile::parse_projectile_types()
{
	switch (type) {
		case (Constants::HighExplosive):
			this->damage = Constants::HIGHEXPLOSIVE_DAMAGE;
			this->explosion_radius = HIGHEXPLOSIVE_RADIUS(this->projectile_radius);
			break;
		case (Constants::ArmourPiercing):
			this->damage = Constants::ARMOURPIERCING_DAMAGE;
			this->explosion_radius = ARMOURPIERCING_RADIUS(this->projectile_radius);
			break;
		case (Constants::AntiTank):
			this->damage = Constants::ANTITANK_DAMAGE;
			this->explosion_radius = ANTITANK_RADIUS(this->projectile_radius);
			break;
		case (Constants::AddTerrain):
			this->damage = Constants::ADDTERRAIN_DAMAGE;
			this->explosion_radius = ADDTERRAIN_RADIUS(this->projectile_radius);
			break;
		case (Constants::Particle):
			this->damage = 0;
			this->explosion_radius = 0;
			break;
		default:
			cout << "Shouldn't end up here!" << "\n";
			break;
	}
}

float Projectile::get_velocity() {return velocity;}

void Projectile::move(float delta_time)
{
	delta_time *= 4;
	x += vx * delta_time;
	y += vy * delta_time;

	this->vy -= gravity * delta_time;
}

float Projectile::get_projection_y()
{
	return projection_y;
}

int Projectile::get_damage()
{
	return damage;
}

float Projectile::get_explosion_radius()
{
	return explosion_radius;
}

float Projectile::get_projectile_radius()
{
	return projectile_radius;
}

bool Projectile::is_collision(point A, point B)
{
	float t = (x - A.first) / (B.first - A.first);

	float projection_y = projection_function(A.second, B.second, t);

	// save the y values of the projecton on the terrain
	this->projection_y = projection_y;

	return (y - projection_y < Constants::COLLISION_ERR);
}

string Projectile::convert_type_to_string(Constants::ProjectileType type)
{
	switch (type) {
		case (Constants::HighExplosive):
			return "HighExplosive";
		case (Constants::ArmourPiercing):
			return "ArmourPiercing"; 
		case (Constants::AntiTank):
			return "AntiTank";
		case (Constants::AddTerrain):
			return "AddTerrain";
		default:
			cout << "Shouldn't end up here!" << "\n";
			return "";
	}
}

Constants::ProjectileType Projectile::get_type()
{
	return type;
}

float Projectile::get_velocity_by_type(Constants::ProjectileType type)
{
	float base_speed = PROJECTILE_VELOCITY(Constants::SCREEN_HEIGHT);

	switch (type) {
		case (Constants::HighExplosive):
			return base_speed;
		case (Constants::ArmourPiercing):
			return base_speed * 0.8f; 
		case (Constants::AntiTank):
			return base_speed * 1.3f;
		case (Constants::AddTerrain):
			return base_speed * 0.9f;
		default:
			cout << "Shouldn't end up here!" << "\n";
			return -1;
	}
}

float Projectile::projection_function(float a, float b, float t)
{
	return a * (1 - t) + b * t;
}

float Projectile::get_x() { return x; }
float Projectile::get_y() { return y; }