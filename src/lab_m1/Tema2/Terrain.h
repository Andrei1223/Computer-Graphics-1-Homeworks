#pragma once

#include <vector>
#include <GL/glew.h>

#include "lab_m1/Tema2/Constants2.h"
#include "components/simple_scene.h"


#include"lab_m1/Tema2/Obstacle.h"
#include"lab_m1/Tema2/Tree.h"
#include"lab_m1/Tema2/House.h"
#include"lab_m1/Tema2/Drone.h"
#include"lab_m1/Tema2/Gate.h"

class Terrain {
public:

    Terrain();
    ~Terrain();

    std::vector<VertexFormat> getVertices();
    std::vector<unsigned int> getIndices();

    void generateObstacles(int numTrees, int numHouses);

    void generatesGates(int numGates);

    glm::vec3 getNextGatePos();

    bool troughAGate(glm::vec3 dronePosition);

    // store the obstacles
    std::vector<Obstacle *> obstacles;
    std::vector<Gate *> gates;

    float random(const glm::vec2 &st);
    float noise(const glm::vec2 &st);

    bool isCollision(glm::vec3 nextPos, float droneRadius);

private:
    // used to create the terrain structure
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int numRows, numCols;

    float squareLength;

    void generateTerrainVertices();

    float rand(float min, float max);
};