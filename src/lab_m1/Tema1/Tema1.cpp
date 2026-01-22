#include "lab_m1/Tema1/Tema1.h"

#include <vector>
#include <iostream>

#include <GLFW/glfw3.h>

#include "lab_m1/Tema1/transformations.h"
#include "lab_m1/Tema1/Square.h"
#include "lab_m1/Tema1/Teren.h"
#include "lab_m1/Tema1/Projectile.h"

using namespace std;
using namespace m1;

typedef std::pair<float, float> point;

Tema1::Tema1()
{
}

Tema1::~Tema1()
{
}

void Tema1::Init()
{
    glm::ivec2 resolution = window->GetResolution(true);
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    Constants::SCREEN_HEIGHT = (float)resolution.y;
    Constants::SCREEN_WIDTH = (float)resolution.x;

    // create the terrain
    terrain = Teren(resolution.x, resolution.y, Constants::FIELD_MAX_DISTANCE, Constants::FIELD_EPSILON); // pass the maximum distance and epsilon value
    cout << resolution.x << " " << resolution.y << "\n";
    terrain.generate_map_array();

    Constants::TankType type;

    string mesh_name;

    if (level_dif == Constants::EASY) {
        type = Constants::SuperOP;
    } else if (level_dif == Constants::MEDIUM) {
        type = Constants::OP;
    } else {
        type = Constants::Normal;
    }

    // place the user tank in a random place and assign a velocity based on the screen width
    pair<point, point> pair = terrain.get_consecutive_points(Constants::SCREEN_WIDTH / 6);
    point A = pair.first;
    tanc = Tanc(A.first, A.second, TANK_VELOCITY(resolution.x), type);
    tanc.compute_collision_params(TANK_WIDTH(resolution.x), TANK_HEIGHT(resolution.y));

    // add enemy tank / tanks
    ai = AI(level_dif, terrain);
    ai.next_tank();

    // create the meshes used for each different object
    Mesh* mesh;
    mesh = Square::CreateSquare("field", glm::vec3(0, -1, 0), 1, glm::vec3(0.7f, 0.9f, 0.4f), true);
    AddMeshToList(mesh);

    mesh = Square::CreateTank("tank_normal", glm::vec3(-0.75f, 0, 0), 1.5, 1, Constants::NORMAL_UPPER_COLOR, Constants::NORMAL_LOWER_COLOR);
    AddMeshToList(mesh);

    mesh = Square::CreateTank("tank_op", glm::vec3(-0.75f, 0, 0), 1.5, 1, Constants::OP_UPPER_COLOR, Constants::OP_LOWER_COLOR);
    AddMeshToList(mesh);

    mesh = Square::CreateTank("tank_superop", glm::vec3(-0.75f, 0, 0), 1.5, 1, Constants::SUPEROP_UPPER_COLOR, Constants::SUPEROP_LOWER_COLOR);
    AddMeshToList(mesh);

    mesh = Square::CreateSquare("barrel", glm::vec3(0, -0.5f, 0), 1, glm::vec3(0.184f, 0.219f, 0.239f), true);
    AddMeshToList(mesh);

    mesh = Square::CreateProjectile("projectile_HighExplosive", glm::vec3(0, 0, 1), 1, 1, Constants::projectile_HE_color);
    AddMeshToList(mesh);

    mesh = Square::CreateProjectile("projectile_ArmourPiercing", glm::vec3(0, 0, 1), 1, 1, Constants::projectile_AP_color);
    AddMeshToList(mesh);

    mesh = Square::CreateProjectile("projectile_AntiTank", glm::vec3(0, 0, 1), 1, 1, Constants::projectile_AT_color);
    AddMeshToList(mesh);

    mesh = Square::CreateProjectile("projectile_AddTerrain", glm::vec3(0, 0, 1), 1, 1, Constants::projectile_AD_color);
    AddMeshToList(mesh);

    mesh = Square::CreateSquare("line", glm::vec3(0, -0.5f, 0), 1, glm::vec3(1, 1, 1), true);
    AddMeshToList(mesh);

    mesh = Square::CreateSquare("health_bar_frame", glm::vec3(0, 0, 1), 1, glm::vec3(1, 1, 1), false);
    AddMeshToList(mesh);

    mesh = Square::CreateSquare("health_bar", glm::vec3(0, 0, 1), 1, glm::vec3(1, 1, 1), true);
    AddMeshToList(mesh);

    mesh = Square::CreateSquare("point", glm::vec3(-0.5f, -0.5f, 1), 1, glm::vec3(1, 1, 1), true);
    AddMeshToList(mesh);
}


void Tema1::FrameStart()
{
    // clears the color buffer and depth buffer
    glClearColor(0.529f, 0.8f, 0.92f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema1::update_terrain(float deltaTimeSeconds)
{
    // update the heights and check if the animation has finnished
    terrain.make_animation(deltaTimeSeconds);

    vector<point> g = terrain.get_height_map();

    int size = g.size();

    // display particles if any
    for (Projectile p : terrain.particles) {
        glm::mat3 pointMatrix(1.0f);

        pointMatrix *= transform2D::Translate(p.get_x(), p.get_y());
        pointMatrix *= transform2D::Scale(p.get_projectile_radius(), p.get_projectile_radius());
        
        RenderMesh2D(meshes["projectile_AddTerrain"], shaders["VertexColor"], pointMatrix);
    }

    point A, B;

    float step = g[1].first - g[0].first;

    // load the terrain
    for (int i = 0; i < size - 1; i++) {
        A = g[i];
        B = g[i + 1];

        // apply operations to smooth the terrain
        glm::mat3 pointMatrix(1.0f);
        pointMatrix *= transform2D::Translate(A.first, A.second);
        pointMatrix *= transform2D::Forfecare(A.first, A.second, B.first, B.second);
        pointMatrix *= transform2D::Scale(step, max(B.second, A.second));

        RenderMesh2D(meshes["field"], shaders["VertexColor"], pointMatrix);
    }
}

// function that renders each frame the tank and the other components
void Tema1::update_tank(float deltaTimeSeconds, Tanc &tank)
{
    float tank_width = tank.get_width();
    float tank_height = tank.get_height();
    float tank_x = tank.get_x();
    float tank_y = tank.get_y();

    auto p = terrain.get_consecutive_points(tanc.get_x());

    // update the y position after the animation
    tanc.move_y(p.first, p.second);

    for (Tanc &aux : ai.enemies) {
        p = terrain.get_consecutive_points(aux.get_x());
        aux.move_y(p.first, p.second);
    }

    // render the tank
    glm::mat3 pointMatrix(1.0f);
    pointMatrix *= transform2D::Translate(tank_x,tank_y);
    pointMatrix *= transform2D::Rotate(tank.get_angle());
    pointMatrix *= transform2D::Scale(tank_width, tank_height);

    RenderMesh2D(meshes[tank.mesh_name], shaders["VertexColor"], pointMatrix);

    tank.update_fire_animation(deltaTimeSeconds);

    // render the barrel
    pointMatrix = glm::mat3(1.0f);
    
    pair<point, point> pair = terrain.get_consecutive_points(tank_x);
    point coords = tank.get_barrel_x_and_y(pair.first, pair.second);

    pointMatrix *= transform2D::Translate(coords.first, coords.second);
    pointMatrix *= transform2D::Rotate(tank.get_angle());
    pointMatrix *= transform2D::Rotate(tank.get_barrel_angle());
    pointMatrix *= transform2D::Scale(BARREL_WIDTH(tank_width), BARREL_HEIGHT(tank_height));

    RenderMesh2D(meshes["barrel"], shaders["VertexColor"], pointMatrix);

    // render the projectiles
    for (Projectile p : tank.projectiles) {
        pointMatrix = glm::mat3(1.0f);

        pointMatrix *= transform2D::Translate(p.get_x(), p.get_y());
        pointMatrix *= transform2D::Scale(p.get_projectile_radius(), p.get_projectile_radius());
        
        RenderMesh2D(meshes["projectile_" + Projectile::convert_type_to_string(p.get_type())], shaders["VertexColor"], pointMatrix);
    }

    // render the trajectory of the tank

    if (!tank.get_is_enemy()) {
        tank.generate_trajectory(terrain, INFINITY, INFINITY);

        for (int i = 0; i < (int)tank.trajectory.size() - 1; i++) {
            pointMatrix = glm::mat3(1.0f);

            float dy = tank.trajectory[i + 1].second - tank.trajectory[i].second;
            float dx = tank.trajectory[i + 1].first - tank.trajectory[i].first;

            // compute the angle between 2 consecutive points to rotate the line
            float angle = atan2(dy, dx);

            float distance = sqrt(dy * dy + dx * dx);

            pointMatrix *= transform2D::Translate(tank.trajectory[i].first, tank.trajectory[i].second);
            pointMatrix *= transform2D::Rotate(angle);
            pointMatrix *= transform2D::Scale(distance, PROJECTILE_TRAJECTORY_HEIGHT(Constants::SCREEN_HEIGHT));

            RenderMesh2D(meshes["line"], shaders["VertexColor"], pointMatrix);
        }
    }

    // render the health bar frame
    pointMatrix = glm::mat3(1.0f);

    pointMatrix *= transform2D::Translate(tank_x - HEALTH_BAR_WIDTH(tank_width) / 2, tank_y + HEALTH_BAR_Y(tank_height));
    pointMatrix *= transform2D::Scale(HEALTH_BAR_WIDTH(tank_width), HEALTH_BAR_HEIGHT(tank_height));

    RenderMesh2D(meshes["health_bar_frame"], shaders["VertexColor"], pointMatrix);

    // render the health bar
    pointMatrix = glm::mat3(1.0f);

    // get the x and y coords of the tank 
    pointMatrix *= transform2D::Translate(tank_x - HEALTH_BAR_WIDTH(tank_width) / 2, tank_y + HEALTH_BAR_Y(tank_height));

    // get the health procent the tank has
    pointMatrix *= transform2D::Scale(HEALTH_BAR_WIDTH(tank_width) * tank.get_health_procent(), 
                                      HEALTH_BAR_HEIGHT(tank_height));

    RenderMesh2D(meshes["health_bar"], shaders["VertexColor"], pointMatrix);

    if (!tank.get_is_enemy()) {
        // render the projectile type near the health bar
        pointMatrix = glm::mat3(1.0f);

        Constants::ProjectileType type = tank.get_current_projectile_type();

        Projectile aux = Projectile(tank_x - HEALTH_BAR_WIDTH(tank_width), tank_y + HEALTH_BAR_Y(tank_height) * 1.05f, 
                                    -1, 0, type, 
                                    PROJECTILE_RADIUS(tank_width, Projectile::convert_type_to_float(type)));

        pointMatrix *= transform2D::Translate(aux.get_x(), aux.get_y());
        pointMatrix *= transform2D::Scale(HEALTH_BAR_HEIGHT(tank_height) * 3.5f, HEALTH_BAR_HEIGHT(tank_height) * 3.5f);
        
        RenderMesh2D(meshes["projectile_" + Projectile::convert_type_to_string(type)], shaders["VertexColor"], pointMatrix);
    }
}

void Tema1::Update(float deltaTimeSeconds)
{
    if (tanc.get_health_procent() <= 0) {
        return;
    }

    terrain.check_particle_collision();

    // update the position for all the particles
    for (Projectile &p : terrain.particles) {
        p.move(deltaTimeSeconds);
    }

    vector<Tanc *> enemies;
    // copy the enemy tanks to another array
    for (Tanc &t : ai.enemies) {
        enemies.push_back(&t);
    }

    update_terrain(deltaTimeSeconds);

    // update the position for all the projectiles
    for (Projectile &p : tanc.projectiles) {
        p.move(deltaTimeSeconds);
    }

    tanc.check_projectile_collision_field(terrain);

    tanc.check_projectile_collision_tank(enemies);

    update_tank(deltaTimeSeconds, tanc);

    // the enemies can only shoot in the player tank
    ai.ai_logic(terrain, tanc, deltaTimeSeconds);
    vector<Tanc *> vect;

    vect.push_back(&tanc);
    for (int i = 0; i < ai.enemies.size(); i++) {
        ai.enemies[i].check_projectile_collision_field(terrain);
        ai.enemies[i].check_projectile_collision_tank(vect);

        for (Projectile &p : ai.enemies[i].projectiles) {
            p.move(deltaTimeSeconds);
        }

        update_tank(deltaTimeSeconds, ai.enemies[i]);
    }   

    // remove dead tanks and increase the health of the player tank
    int increment = ai.remove_dead_tanks();

    // for each distroied tank the player gets half of the total enemy tank health
    tanc.add_health(increment);
}


void Tema1::FrameEnd()
{
}



void Tema1::OnInputUpdate(float deltaTime, int mods)
{
    pair<point, point> pair;

    pair = terrain.get_consecutive_points(tanc.get_x());

    // move the tank on the X axis
    if (window->KeyHold(GLFW_KEY_A)) {
        tanc.move_x(-deltaTime * tanc.get_velocity(), pair.first, pair.second);

        tanc.move_y(pair.first, pair.second);
    } else if (window->KeyHold(GLFW_KEY_D)) {
        tanc.move_x(deltaTime * tanc.get_velocity(), pair.first, pair.second);

        tanc.move_y(pair.first, pair.second);
    }
    
    if (window->KeyHold(GLFW_KEY_X)) {
        tanc.change_projectile_type();
    }
    
    if (window->KeyHold(GLFW_KEY_SPACE)) {

        auto projectile = tanc.create_projectile(pair.first, pair.second);

        // make the tank shoot a projectile only if the cooldown has expired
        tanc.shoot(projectile);
    }
}


void Tema1::OnKeyPress(int key, int mods)
{
    // Add key press event
}


void Tema1::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
    this->tanc.generate_trajectory(terrain, mouseX, Constants::SCREEN_HEIGHT - mouseY);
}


void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema1::OnWindowResize(int width, int height)
{
}
