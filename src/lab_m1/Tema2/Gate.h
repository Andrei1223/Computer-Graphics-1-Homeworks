#pragma once

#include <vector>

#include "lab_m1/Tema2/Constants2.h"
#include "lab_m1/Tema2/Obstacle.h"
#include "components/simple_scene.h"


class Gate{
public:

    Gate(float x, float y, float z);

    static void generateVertices(std::vector<VertexFormat>& vertices, glm::vec3 color);
    static void generateIndices();

    // checks for collision with the margins of the gate
    bool isCollision(float x, float y, float z, float radius);

    // check if the drone has passed trough the interior of the gate
    bool troughGate(float x, float y, float z);

    glm::vec3 getPosition();
    float getHeight();

    static std::vector<VertexFormat> getNormalVertices();
    static std::vector<VertexFormat> getNextVertices();
    static std::vector<unsigned int> getIndices();

    bool isNextGate;

protected:

    glm::vec3 position;
    float height, width;

    static std::vector<VertexFormat> normalVertices;
    static std::vector<VertexFormat> nextVertices;
    static std::vector<unsigned int> indices;
};