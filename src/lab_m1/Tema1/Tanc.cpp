#include "lab_m1/Tema1/Tanc.h"

#include <vector>
#include <utility>
#include <iostream>

#include "core/engine.h"
#include "utils/glm_utils.h"

#include "lab_m1/Tema1/Square.h"

using namespace std::chrono;

using namespace std;


Tanc::Tanc() {

}

Tanc::~Tanc() {

}

Tanc::Tanc(float x, float y, float velocity, Constants::TankType type, bool inverted_barrel)
{
    this->x = x;
    this->y = y;
    this->barrel_velocity = 0.75f;
    this->velocity = velocity;
    this->type = type;

    this->is_firing = false;

    bool is_enemy = inverted_barrel;
    this->is_enemy = is_enemy;

    // initial value is 25 degerees
    if (inverted_barrel) {
        barrel_angle = M_PI - Constants::TANK_BARREL_ANGLE;
    } else {
        barrel_angle = Constants::TANK_BARREL_ANGLE;
    }

    parse_tank_types();
}

float Tanc::get_height() {return height;}
float Tanc::get_width() {return width;}


void Tanc::parse_tank_types()
{
    float cooldown;

    switch (type) {
    case Constants::Normal:
        this->mesh_name = "tank_normal";
        cooldown = Constants::NORMAL_FIRE_RATE;
        this->total_health = Constants::NORMAL_HEALTH;
        // assign the projectile types this tank can shoot
        projectile_types.push_back(make_pair(Constants::HighExplosive, INFINITY));
        projectile_types.push_back(make_pair(Constants::AddTerrain, 5));
        break;
    case Constants::OP:
        this->mesh_name = "tank_op";
        cooldown = Constants::OP_FIRE_RATE;
        this->total_health = Constants::OP_HEALTH;
        // assign the projectile types this tank can shoot
        projectile_types.push_back(make_pair(Constants::ArmourPiercing, INFINITY));
        projectile_types.push_back(make_pair(Constants::HighExplosive, INFINITY));
        projectile_types.push_back(make_pair(Constants::AddTerrain, 10));
        break;
    case Constants::SuperOP:
        this->mesh_name = "tank_superop";
        cooldown = Constants::SUPEROP_FIRE_RATE;
        this->total_health = Constants::SUPEROP_HEALTH;
        // assign the projectile types this tank can shoot
        projectile_types.push_back(make_pair(Constants::AntiTank, INFINITY));
        projectile_types.push_back(make_pair(Constants::HighExplosive, INFINITY));
        projectile_types.push_back(make_pair(Constants::ArmourPiercing, INFINITY));
        projectile_types.push_back(make_pair(Constants::AddTerrain, INFINITY));
        break;
    
    default:
        cout << "Error it shouldn't get here!" << "\n";
        break;
    }

    // convert from int into seconds
    this->cooldown = cooldown;

    this->current_health = this->total_health;

    // assign the current projectile type as the first element in the array
    this->current_projectile = projectile_types[0].first;

    // get the current time
    last_projectile_time = high_resolution_clock::now();

    last_change_projectile_time = high_resolution_clock::now();
}


void Tanc::compute_collision_params(float width, float height)
{
    this->width = width;
    this->height = height;
}

void Tanc::take_damage(int damage)
{
    this->current_health -= damage;
}

bool Tanc::projectile_collision(Projectile p)
{
    // compute the distance between the tank and the projectile
    float collision_area_x = x;
    float collision_area_y = y + height / 2; // TODO maybe change because the tank is higher

    float radius_x = width / 2;
    float radius_y = height / 2;

    float dx = p.get_x() - collision_area_x;
    float dy = p.get_y() - collision_area_y;

    // scale circle center to normalize the ellipse
    float xPrime = dx / radius_x;
    float yPrime = dy / radius_y;

    // compute transformed circle radius
    float transformedRadius = p.get_explosion_radius() / std::sqrt(radius_x * radius_x + radius_y * radius_y);

    // calculate distance from ellipse center to the circle center
    float distance = std::sqrt(xPrime * xPrime + yPrime * yPrime);

    return distance <= (1 + transformedRadius);
}

// method that checks all the enemies of the current tank, if they have been hit by this tank
void Tanc::check_projectile_collision_tank(vector<Tanc *> tancs)
{
    std::vector<int> indexes;
    Projectile p;

    // traverse each projectile
    for (int i = 0; i < projectiles.size(); i++) {
        
        // traverse each tank
        for (Tanc *t : tancs) {
            // check if the i-th projectile has hit the 't' tank
            if (t->projectile_collision(projectiles[i])) {
                // add the projectile into the array to be removed
                indexes.push_back(i);

                // update the health of the tank
                t->take_damage(projectiles[i].get_damage());
            }
        }
    }


    // remove the projectiles that hit a tank
    for (int index : indexes) {
        projectiles.erase(projectiles.begin() + index);
    }
}


float Tanc::get_health_procent()
{
    return (float) current_health / (float) total_health;
}

// method that checks if the tank can shoot meaninf the cooldown has expired or if it has bullets(if it is using limited projectiles)
bool Tanc::can_shoot()
{
    // check if the tank has that type of bullets
    for (pair<Constants::ProjectileType, int> p : projectile_types) {
        // check if the type is the current one
        if (p.first == current_projectile) {
            // and check if is has bullets for this type
            if (p.second == INFINITY || p.second > 0)
                break;
            else
                return false;
        }
    }

    auto present_time = high_resolution_clock::now();

    float elapsed_time = duration<float>(present_time - last_projectile_time).count();

    return elapsed_time > cooldown;
}

float Tanc::get_barrel_angle() {return barrel_angle;}


string Tanc::convert_type_to_str(Constants::TankType t)
{
    switch (t) {
    case Constants::Normal:
        return "normal";
    case Constants::OP:
        return "op";
    case Constants::SuperOP:
        return "superop";
    default:
        cout << "Error it shouldn't get here!" << "\n";
        return "";
        break;
    }
}

void Tanc::change_projectile_type()
{
    // get the current type
    auto present_time = high_resolution_clock::now();

    // compute the time that has passed since the last change
    float elapsed_time = duration<float>(present_time - last_change_projectile_time).count();

    // check if it is lower than the decided cooldown
    if (elapsed_time < Constants::CHANGE_TYPE_COOLDOWN)
        return;

    // update the last changed time
    last_change_projectile_time = present_time;


    // traverse all projectile types this tank can shoot
    for (int i = 0; i < projectile_types.size(); i++) {
        if (current_projectile == projectile_types[i].first) {
            // if it is the last element cycle to start
            if (i + 1 == projectile_types.size()) {
                current_projectile = projectile_types[0].first;
            } else {
                // else move to the next element in the array
                current_projectile = projectile_types[i + 1].first;
            }

            // exit the loop after the element has been changed
            break;
        }
    }
}

Constants::ProjectileType Tanc::get_current_projectile_type()
{
    return current_projectile;
}


void Tanc::increment_barrel_angle(float dt)
{
    // lower than 155 degrees
    if (dt > 0 && barrel_angle + dt < M_PI - Constants::TANK_BARREL_ANGLE) {
        barrel_angle += dt * barrel_velocity;
    }
    // higher than 25 degrees
    else if (dt < 0 && barrel_angle + dt > Constants::TANK_BARREL_ANGLE) {
        barrel_angle += dt * barrel_velocity;
    }
}

void Tanc::move_x(float dx, point A, point B)
{
    if (dx > 0 && x + width / 2 + dx > Constants::SCREEN_WIDTH) {
        // nop
    } else if (dx < 0 && x + dx - width / 2 < 0) {
        // nop
    } else {
        float m = (B.second - A.second) / (B.first - A.first);
        float c, orientation = -1;

        if (dx > 0) {

        } else {

        }

        if (m > 0) {
            c = dx > 0 ? 0.5f : 1.25f;
        } else if (m < 0) {
            c = dx > 0 ? 1.25f : 0.5f;
        } else {
            c = 1;
        }

        x += c * dx;
        
    }
}

void Tanc::compute_angle(point A, point B)
{
    angle = glm::atan2(B.second - A.second, B.first - A.first);
}

float Tanc::get_angle() {return angle;}

Projectile Tanc::create_projectile(point A, point B)
{
    point coords = get_barrel_x_and_y(A, B);

    Constants::ProjectileType type = current_projectile;

    auto projectile = Projectile(coords.first, // x initial coord
                                coords.second, // y initial coord
                                Projectile::get_velocity_by_type(type),  // the velocity calculatet based on the screen width
                                barrel_angle + angle, // the angle
                                type, // the type
                                PROJECTILE_RADIUS(width, Projectile::convert_type_to_float(type)) // the radius
                                );


    return projectile;
    
}

void Tanc::shoot(Projectile p)
{
    // check if the tank can shoot
    if (this->can_shoot()) {

        this->last_projectile_time = high_resolution_clock::now();

        // decrement the number of bullets if it is limited
        for (pair<Constants::ProjectileType, int> &p : projectile_types) {
            // check if the type is the current one
            if (p.first == current_projectile) {
                // and check if the type has limited bullets
                if (p.second == INFINITY)
                    break;
                
                // decrement the number of bullets
                p.second--;
            }
        }

        this->is_firing = true;
        this->fire_animation_time = Constants::MAX_FIRE_ANIMATION_TIME;

        waiting_projectiles.push_back(p);
    }
}

// method that updates at each frame the time the animation has been active
void Tanc::update_fire_animation(float deltaTime)
{
    if (is_firing) {
        fire_animation_time -= deltaTime;

        if (fire_animation_time <= 0.0f) {
            is_firing = false;
            fire_animation_time = 0.0f;
        } else if (fire_animation_time >= Constants::MAX_FIRE_ANIMATION_TIME / 2 && !waiting_projectiles.empty()) {
            // add the projectile to the tank array
            projectiles.push_back(waiting_projectiles.back());

            // remove from the waiting list
            waiting_projectiles.pop_back();
        }
    }
}

// Function to find multiple solutions for theta in the range [0, pi]
std::vector<float> Tanc::findThetas(float x, float x0, float y, float y0, float v, float g)
{
    std::vector<float> solutions;
    float intervalWidth = 2 * M_PI / 500;

    try {
        float theta = calculate_required_angle(x, y, x0, y0, v, g);
        solutions.push_back(theta);
    } catch (const std::invalid_argument&) {
        // Nu există soluții valide
    }

    return solutions;
}


bool Tanc::generate_trajectory(Teren t, float target_x, float target_y)
{
    trajectory.clear();
    trajectory.shrink_to_fit();

    if (target_x == INFINITY && target_y == INFINITY) {
        // update teh target coords woth the old mouse coords
        target_x = mouse_x;
        target_y = mouse_y;
    } else {
        // save the mouse coords
        mouse_x = target_x;
        mouse_y = target_y;
    }

    float velocity = Projectile::get_velocity_by_type(current_projectile);

    auto pair = t.get_consecutive_points(x);
    point coords = get_barrel_x_and_y(pair.first, pair.second);

    float tank_x = coords.first;
    float tank_y = coords.second;
    float gravity = GRAVITY(Constants::SCREEN_HEIGHT);
    float time_step = 0.1f;


    auto vect = findThetas(target_x, tank_x, target_y, tank_y, velocity, gravity);

    if (!vect.empty()) {
        this->barrel_angle = vect[0] - angle;
        float angle = vect[0];  // Folosim unghiul calculat
        float vx = glm::cos(angle) * velocity;
        float vy = glm::sin(angle) * velocity;

        // Generează punctele traiectoriei
        while (0 <= tank_x && tank_x <= Constants::SCREEN_WIDTH && tank_y >= 0) {
            trajectory.push_back(make_pair(tank_x, tank_y));

            // Update la coordonate
            tank_x += vx * time_step;
            tank_y += vy * time_step;

            // Aplică gravitatea
            vy -= gravity * time_step;
        }

        return true;
    } else {
        return false;
    }

}

float Tanc::calculate_required_angle(float x, float y, float x0, float y0, float v, float g)
{
    float dx = x - x0;
    float dy = y - y0;
    float v2 = v * v;
    float under_sqrt = v2 * v2 - g * (g * dx * dx + 2 * dy * v2);

    if (under_sqrt < 0) {
        throw std::invalid_argument("Nu există un unghi care să atingă punctul");
    }

    float theta1 = std::atan((v2 + std::sqrt(under_sqrt)) / (g * dx));
    float theta2 = std::atan((v2 - std::sqrt(under_sqrt)) / (g * dx));


    if (dx < 0) {
        theta1 += M_PI;
        theta2 += M_PI;
        return std::min(theta1, theta2);
    }

    return std::max(theta1, theta2);  // sau alege theta2 pentru traiectorii mai înalte
}

void Tanc::move_y(point A, point B)
{
    float t = (x - A.first) / (B.first - A.first);

    y = A.second + t * (B.second - A.second);

    compute_angle(A, B);
}

point Tanc::get_barrel_x_and_y(point A, point B)
{
    float l = height * 1.05f;

    float d = sqrt((B.first - A.first) * (B.first - A.first) + (B.second - A.second) * (B.second - A.second));

    float aux_x, aux_y, dxy = 0;

    aux_x = x - l * (B.second - A.second) / d;
    aux_y = y + l * (B.first - A.first) / d;

    // if the shooting animation is active then move the barrel
    if (is_firing) {
        // Calculate recoil distance based on the fire animation time
        dxy = (fire_animation_time / Constants::MAX_FIRE_ANIMATION_TIME - 0.5f) * BARREL_WIDTH(width) / 1.5f;
        
        // adjust aux_x and aux_y to move along the barrel direction
        aux_x -= dxy * cos(barrel_angle);
        aux_y -= dxy * sin(barrel_angle);
    }

    return std::make_pair(aux_x, aux_y);
}

float Tanc::get_velocity()
{
    return velocity;
}

// function that checks all the projectiles from this tank and deletes them if the collision has happened
void Tanc::check_projectile_collision_field(Teren &t)
{
    vector<int> indexes;
    Projectile p;

    for (int i = 0; i < projectiles.size(); i++) {
        pair<point, point> pair;

        p = projectiles[i];

        // get the consecutive points to compute the projection on the terrain
        pair = t.get_consecutive_points(p.get_x());

        // check if the projectile has hit the terrain
        if (p.is_collision(pair.first, pair.second)) {
            auto center = make_pair(p.get_x(), p.get_projection_y());

            t.projectile_hit(center, p, p.get_type() != Constants::AddTerrain);

            indexes.push_back(i);
        }
    }

    // remove the projectiles that hit the surface
    for (int i = indexes.size() - 1; i >= 0; --i) {
        projectiles.erase(projectiles.begin() + indexes[i]);
    }
}

float Tanc::get_x()
{
    return x;
}
float Tanc::get_y()
{
    return y;
}

bool Tanc::get_is_enemy()
{
    return is_enemy;
}

void Tanc::add_health(int dx)
{
    current_health += dx;

    if (current_health > total_health)
        current_health = total_health;
}

int Tanc::get_total_health() {return total_health;}