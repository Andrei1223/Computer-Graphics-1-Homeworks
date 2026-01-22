#include "lab_m1/Tema2/Terrain.h"

#include <random>
#include <iostream>

using namespace std;

Terrain::~Terrain()
{
    // free the memory used for the obstacles
    for (Obstacle *o : obstacles) {
        delete o;
    }

    for (Gate *g : gates) {
        delete g;
    }
}

Terrain::Terrain()
{
    this->numCols = Constants2::MAP_NUM_SQUARES_ROW;
    this->numRows = Constants2::MAP_NUM_SQUARES_ROW;

    this->squareLength = Constants2::MAP_SQUARE_LENGTH;

    generateTerrainVertices();
}

/*
    function that returns the coordinates of the next gate the player has to pass trough
*/
glm::vec3 Terrain::getNextGatePos()
{
    for (Gate *g : gates) {
        if (g->isNextGate)
            return g->getPosition() + glm::vec3(0, g->getHeight() / 1.5f, 0);
    }

    return glm::vec3(100, 100, 100);
}

bool Terrain::troughAGate(glm::vec3 dronePosition)
{
    int index = 0;
    for (Gate *g : gates) {
        if (g->isNextGate && 
            g->troughGate(dronePosition.x,
                        dronePosition.y,
                        dronePosition.z)) {
            // set the gate as passed
            g->isNextGate = false;

            // select another next gate
            if (index + 1< gates.size())
                gates[index + 1]->isNextGate = true;

            return true;
        }

        index++;
    }

    return false;
}

void Terrain::generateTerrainVertices()
{
    // generate the vertices for the terrain
    for (int i = 0; i < numCols + 1; i++) {
        for (int j = 0; j < numRows + 1; j++) {
            auto vertex = VertexFormat(glm::vec3(i * squareLength, 0, j * squareLength), // coords
                                        glm::vec3(0, 1, 0), // normal vector
                                        glm::vec3(0.2, 0.8, 0.2)); // color

            vertices.push_back(vertex);
        }
    }

    int top_left, top_right, bottom_left, bottom_right;

    // generate indices for the terrain grid
    for (int i = 0; i < numCols; i++) {
        for (int j = 0; j < numRows; j++) {
            // calculate indices for the four corners of the current cell
            top_left = i * (numRows + 1) + j;
            top_right = top_left + 1;
            bottom_left = top_left + (numRows + 1);
            bottom_right = bottom_left + 1;


            // create the 2 triangles for each square
            indices.push_back(top_left);
            indices.push_back(bottom_left);
            indices.push_back(top_right);

            indices.push_back(top_right);
            indices.push_back(bottom_left);
            indices.push_back(bottom_right);
        }
    }
}

void Terrain::generatesGates(int numGates)
{
    struct Point {
        float x, z;
    };

    float minCoords = -Constants2::MAP_LENGTH / 2;
    float maxCoords = Constants2::MAP_LENGTH / 2;

    float x, z, width = Constants2::GATE_LENGTH_OX, distance;

    bool first_gate = true;

    std::vector<struct Point> positions;

    positions.push_back({Constants2::DRONE_STARTING_POSITION.x, Constants2::DRONE_STARTING_POSITION.z});

    for (int i = 0; i < numGates; i++) {

        // loop until a valid pair of x,z coords is found
        while (1) {
            x = rand(minCoords + Constants2::GATE_LENGTH_OX / 2, maxCoords - Constants2::GATE_LENGTH_OX / 2);
            z = rand(minCoords + Constants2::GATE_LENGTH_OX / 2, maxCoords - Constants2::GATE_LENGTH_OX / 2);

            bool exit = true;
            // check if there is another gate near the selected coords
            for (struct Point p : positions) {

                distance = width / 2.0f + width / 2.0f;
                // check the collision with other obstacles
                if (!(p.x + distance <= x || x + distance <= p.x ||
                        p.z + distance <= z || z + distance <= p.z)) {

                    exit = false;
                    break;
                }
            }

            // check if there is another obstacle near the selected coords
            for (Obstacle *o : obstacles) {

                distance = o->width / 2.0f + width / 2.0f;
                // check the collision with other obstacles
                if (!(o->x + distance <= x || x + distance <= o->x ||
                        o->z + distance <= z || z + distance <= o->z)) {

                    exit = false;
                    break;
                }
            }

            if (exit)
                break;
        }

        positions.push_back({x, z});

        auto gate = new Gate(x, 0, z);

        gate->isNextGate = first_gate;

        if (first_gate) {
            first_gate = false;
        }

        gates.push_back(gate);
    }
}


void Terrain::generateObstacles(int numTrees, int numHouses)
{
    struct ObjectCoords{
        float x, z;
        float max_width;
    };

    float minCoords = -Constants2::MAP_LENGTH / 2;
    float maxCoords = Constants2::MAP_LENGTH / 2;

    float x, y, z, width, height, distance;

    // generate the vertices for the tree object only once
    Tree::generateVertices();

    // add the trees on the map
    vector<struct ObjectCoords> positions;

    // add the position of the player
    positions.push_back({Constants2::DRONE_STARTING_POSITION.x,
                        Constants2::DRONE_STARTING_POSITION.z,
                        Constants2::DRONE_RADIUS * 2});

    // add the houses on the map
    for (int i = 0; i < numHouses; i++) {
        // loop until a valid x, z, width pair is found
        while (1) {
            x = rand(minCoords + Constants2::HOUSE_MAX_WIDTH / 2, maxCoords - Constants2::HOUSE_MAX_WIDTH / 2);
            z = rand(minCoords + Constants2::HOUSE_MAX_WIDTH / 2, maxCoords - Constants2::HOUSE_MAX_WIDTH / 2);
            height = rand(Constants2::HOUSE_MAX_HEIGHT * 0.8f, Constants2::HOUSE_MAX_HEIGHT);
            width = rand(Constants2::HOUSE_MAX_WIDTH * 0.85f, Constants2::HOUSE_MAX_WIDTH);

            bool exit = true;

            // check if there is another obstacle near the selected coords
            for (struct ObjectCoords p : positions) {
                distance = p.max_width / 2.0f + width / 2.0f;
                // check the collision with other obstacles
                if (!(p.x + distance <= x || x + distance <= p.x ||
                        p.z + distance <= z || z + distance <= p.z)) {

                    exit = false;
                    break;
                }
            }

            if (exit)
                break;
        }

        positions.push_back({x, z, width});
        //y = noise(glm::vec2(x + 25.0f, z + 25.0f) * 0.4f) * 0.95f;

        //y = noise(glm::vec2(x + Constants2::MAP_LENGTH / 2, z + Constants2::MAP_LENGTH / 2) * 0.4f) * 0.95f;
        y = noise(glm::vec2(x, z) * 0.4f) * 0.95f;

        obstacles.push_back(new House(x, y, z, height, width));
    }

    for (int i = 0; i < numTrees; i++) {
        // loop until a valid x, z, width pair is found
        while (1) {
            x = rand(minCoords + Constants2::TREE_MAX_WIDTH / 2, maxCoords - Constants2::TREE_MAX_WIDTH / 2);
            z = rand(minCoords + Constants2::TREE_MAX_WIDTH / 2, maxCoords - Constants2::TREE_MAX_WIDTH / 2);
            height = rand(Constants2::TREE_MAX_HEIGHT * 0.8f, Constants2::TREE_MAX_HEIGHT);
            width = rand(Constants2::TREE_MAX_WIDTH * 0.85f, Constants2::TREE_MAX_WIDTH);


            bool exit = true;

            // check if there is another obstacle near the selected coords
            for (struct ObjectCoords p : positions) {
                distance = p.max_width / 2.0f + width / 2.0f;
                // check the collision with other obstacles
                if (!(p.x + distance <= x || x + distance <= p.x ||
                        p.z + distance <= z || z + distance <= p.z)) {

                    exit = false;
                    break;
                }
            }

            if (exit)
                break;
        }

        positions.push_back({x, z, width});
        y = noise(glm::vec2(x, z) * 0.4f) * 0.95f;

        obstacles.push_back(new Tree(x, y, z, height, width));
    }

    House::generateVertices();
}

float Terrain::random(const glm::vec2& st)
{
    return glm::fract(std::sin(glm::dot(st, glm::vec2(12.9898f, 78.233f))) * 58.5453123f);
}

// noise function identical to the one in vertex shader
float Terrain::noise(const glm::vec2& st)
{
    glm::vec2 i = glm::floor(st);
    glm::vec2 f = glm::fract(st);

    // four corners in 2D of a tile
    float a = random(i);
    float b = random(i + glm::vec2(1.0f, 0.0f));
    float c = random(i + glm::vec2(0.0f, 1.0f));
    float d = random(i + glm::vec2(1.0f, 1.0f));

    // smooth interpolation
    glm::vec2 u = f * f * (3.0f - 2.0f * f);

    float aux1 = glm::mix(a, b, u.x);
    float aux2 = (c - a) * u.y * (1.0f - u.x);
    float aux3 = (d - b) * u.x * u.y;

    return aux1 + aux2 + aux3;
}

// function that checks if there is a collision between the player and an obstacle
bool Terrain::isCollision(glm::vec3 nextPos, float droneRadius)
{
    float x, y, z, radius;

    x = nextPos.x;
    y = nextPos.y;
    z = nextPos.z;

    // check collision for the player drone with all the obstacles
    for (Obstacle *o : obstacles) {
        if (o->isCollision(x, y, z, droneRadius))
            return true;
    }

    // check collision with the frames of the gate
    for (Gate *g : gates)
        if (g->isCollision(x, y, z, droneRadius)) {
            return true;
        }

    // collision with the ground on the OY axis
    if (y - droneRadius < noise(glm::vec2(x, z)))
        return true;

    return false;
}

float Terrain::rand(float min, float max)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    // define the distribution range
    std::uniform_real_distribution<float> distrib(min, max);

    return distrib(gen);
}

std::vector<VertexFormat> Terrain::getVertices()
{
    return this->vertices;
}

std::vector<unsigned int> Terrain::getIndices()
{
    return this->indices;
}
