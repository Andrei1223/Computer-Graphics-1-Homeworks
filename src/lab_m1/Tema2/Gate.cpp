#include "lab_m1/Tema2/Gate.h"

#include <iostream>

using namespace std;

vector<VertexFormat> Gate::normalVertices;
vector<VertexFormat> Gate::nextVertices;
vector<unsigned int> Gate::indices;

Gate::Gate(float x, float y, float z)
{
    this->position = glm::vec3(x, y, z);

    this->height = Constants2::GATE_LENGTH_OY;
    this->width = Constants2::GATE_LENGTH_OX;

    this->isNextGate = false;

    if (indices.size() == 0) {
        generateIndices();
        generateVertices(normalVertices, Constants2::GATE_NORMAL_COLOR);
        generateVertices(nextVertices, Constants2::GATE_NEXT_COLOR);
    }
}

float Gate::getHeight() { return height; }

glm::vec3 Gate::getPosition() { return position; }

vector<VertexFormat> Gate::getNormalVertices() { return normalVertices; }

vector<VertexFormat> Gate::getNextVertices() { return nextVertices; }

vector<unsigned int> Gate::getIndices() { return indices; }

bool Gate::isCollision(float x, float y, float z, float radius)
{
    float length_ox = Constants2::GATE_LENGTH_OX;
    float length_oz = Constants2::GATE_LENGTH_OZ;
    float length_oy = Constants2::GATE_LENGTH_OY;

    /*
        check collision with the first leg
    */

    glm::vec3 droneCenter = glm::vec3(x, y, z);
    glm::vec3 boxMin = glm::vec3(-length_ox / 2.0f, 0, -length_oz / 2.0f);
    glm::vec3 boxMax = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, length_oy, length_oz / 2.0f);

    glm::vec3 closestPoint = glm::clamp(droneCenter, position + boxMin, position + boxMax);

    float distanceSquared = glm::distance2(droneCenter, closestPoint);

    // compare with the sphere radius
    if (distanceSquared <= radius * radius)
        return true;

    /*
        check collision with the second leg
    */

    boxMin = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, 0, -length_oz / 2.0f);
    boxMax = glm::vec3(length_ox / 2.0f, length_oy, length_oz / 2.0f);

    closestPoint = glm::clamp(droneCenter, position + boxMin, position + boxMax);

    distanceSquared = glm::distance2(droneCenter, closestPoint);

    // compare with the sphere radius
    if (distanceSquared <= radius * radius)
        return true;
    
    /*
        check collision with the upper part
    */

    boxMin = glm::vec3(-length_ox / 2.0, length_oy - length_oz / 2.0f, -length_oz / 2.0f);
    boxMax = glm::vec3(length_ox / 2.0f, length_oy, length_oz / 2.0f);

    closestPoint = glm::clamp(droneCenter, position + boxMin, position + boxMax);

    distanceSquared = glm::distance2(droneCenter, closestPoint);

    // compare with the sphere radius
    if (distanceSquared <= radius * radius)
        return true;

    /*
        check collision with the lower part
    */

    boxMin = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT, -length_oz / 2.0f);
    boxMax = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f, length_oz / 2.0f);

    closestPoint = glm::clamp(droneCenter, position + boxMin, position + boxMax);

    distanceSquared = glm::distance2(droneCenter, closestPoint);

    // compare with the sphere radius
    if (distanceSquared <= radius * radius)
        return true;

    return false;
}

bool Gate::troughGate(float x, float y, float z)
{
    float length_ox = Constants2::GATE_LENGTH_OX;
    float length_oz = Constants2::GATE_LENGTH_OZ;
    float length_oy = Constants2::GATE_LENGTH_OY;

    float minOX = position.x - length_ox / 2.0f + length_oz / 2.0f;
    float maxOX = position.x + length_ox / 2.0f - length_oz / 2.0f;

    float minOZ = position.z - length_oz / 2.0f;
    float maxOZ = position.z + length_oz / 2.0f;

    float minOY = position.y - Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f;
    float maxOY = position.y + length_oy - length_oz / 2.0f;

    return (x >= minOX && x <= maxOX) &&
           (z >= minOZ && z <= maxOZ) &&
           (y >= minOY && y <= maxOY);
}

void Gate::generateVertices(std::vector<VertexFormat>& vertices, glm::vec3 color)
{
    float length_ox = Constants2::GATE_LENGTH_OX;
    float length_oz = Constants2::GATE_LENGTH_OZ;
    float length_oy = Constants2::GATE_LENGTH_OY;

    glm::vec3 point;

    // A
    point = glm::vec3(-length_ox / 2.0f, 0, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // B
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, 0, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // C
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, 0, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // D
    point = glm::vec3(-length_ox / 2.0f, 0, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));



    // E
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, 0, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // F
    point = glm::vec3(length_ox / 2.0f, 0, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // G
    point = glm::vec3(length_ox / 2.0f, 0, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // H
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, 0, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));



    // I
    point = glm::vec3(-length_ox / 2.0f, length_oy, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // J
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, length_oy, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // K
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, length_oy, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // L
    point = glm::vec3(-length_ox / 2.0f, length_oy, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));



    // M
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, length_oy, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // N
    point = glm::vec3(length_ox / 2.0f, length_oy, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // O
    point = glm::vec3(length_ox / 2.0f, length_oy, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // P
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, length_oy, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // the middle bar

    // Q
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // R
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // S
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // T
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));



    // U
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // V
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // W
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // X
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, Constants2::GATE_MIDDLE_HEIGHT + length_oz / 2.0f, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // the upper bar

    // 24
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, length_oy - length_oz / 2.0f, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // 25
    point = glm::vec3(-length_ox / 2.0f + length_oz / 2.0f, length_oy - length_oz / 2.0f, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // 26
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, length_oy - length_oz / 2.0f, length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

    // 27
    point = glm::vec3(length_ox / 2.0f - length_oz / 2.0f, length_oy - length_oz / 2.0f, -length_oz / 2.0f);
    vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), color));

}

// function that connects the points
void Gate::generateIndices()
{
    /*
        generate left part
    */

    indices.push_back('A' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('J' - 'A');

    indices.push_back('J' - 'A');
    indices.push_back('I' - 'A');
    indices.push_back('A' - 'A');


    indices.push_back('A' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('L' - 'A');

    indices.push_back('L' - 'A');
    indices.push_back('I' - 'A');
    indices.push_back('A' - 'A');


    indices.push_back('B' - 'A');
    indices.push_back('C' - 'A');
    indices.push_back('K' - 'A');

    indices.push_back('K' - 'A');
    indices.push_back('J' - 'A');
    indices.push_back('B' - 'A');


    indices.push_back('C' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('L' - 'A');

    indices.push_back('L' - 'A');
    indices.push_back('K' - 'A');
    indices.push_back('C' - 'A');

    /*
        generate right part
    */

    indices.push_back('E' - 'A');
    indices.push_back('F' - 'A');
    indices.push_back('N' - 'A');

    indices.push_back('N' - 'A');
    indices.push_back('M' - 'A');
    indices.push_back('E' - 'A');


    indices.push_back('F' - 'A');
    indices.push_back('G' - 'A');
    indices.push_back('O' - 'A');

    indices.push_back('O' - 'A');
    indices.push_back('N' - 'A');
    indices.push_back('F' - 'A');


    indices.push_back('H' - 'A');
    indices.push_back('G' - 'A');
    indices.push_back('O' - 'A');

    indices.push_back('O' - 'A');
    indices.push_back('P' - 'A');
    indices.push_back('H' - 'A');


    indices.push_back('E' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back('P' - 'A');

    indices.push_back('P' - 'A');
    indices.push_back('M' - 'A');
    indices.push_back('E' - 'A');


    /*
        generate middle part
    */
    indices.push_back('Q' - 'A');
    indices.push_back('S' - 'A');
    indices.push_back('W' - 'A');

    indices.push_back('W' - 'A');
    indices.push_back('U' - 'A');
    indices.push_back('Q' - 'A');


    indices.push_back('S' - 'A');
    indices.push_back('T' - 'A');
    indices.push_back('X' - 'A');

    indices.push_back('X' - 'A');
    indices.push_back('W' - 'A');
    indices.push_back('S' - 'A');


    indices.push_back('Q' - 'A');
    indices.push_back('R' - 'A');
    indices.push_back('V' - 'A');

    indices.push_back('V' - 'A');
    indices.push_back('U' - 'A');
    indices.push_back('Q' - 'A');


    indices.push_back('T' - 'A');
    indices.push_back('R' - 'A');
    indices.push_back('V' - 'A');

    indices.push_back('V' - 'A');
    indices.push_back('X' - 'A');
    indices.push_back('T' - 'A');

    /*
        upper part
    */

    indices.push_back('J' - 'A');
    indices.push_back('K' - 'A');
    indices.push_back('P' - 'A');

    indices.push_back('P' - 'A');
    indices.push_back('M' - 'A');
    indices.push_back('J' - 'A');


    indices.push_back('J' - 'A');
    indices.push_back(24);
    indices.push_back(26);

    indices.push_back(26);
    indices.push_back('M' - 'A');
    indices.push_back('J' - 'A');


    indices.push_back(24);
    indices.push_back(25);
    indices.push_back(27);

    indices.push_back(27);
    indices.push_back(26);
    indices.push_back(24);


    indices.push_back('K' - 'A');
    indices.push_back(25);
    indices.push_back(27);

    indices.push_back(27);
    indices.push_back('P' - 'A');
    indices.push_back('K' - 'A');

}
