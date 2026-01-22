#pragma once

#include <vector>
#include <GL/glew.h>

#include "components/simple_scene.h"


class Plain {
public:

    Plain();
    ~Plain();

    std::vector<glm::vec3> getVertices();
    std::vector<glm::vec3> getNormals();
    std::vector<glm::vec2> getTextCoords();
    std::vector<unsigned int> getIndices();

    float MAP_LENGTH = 50;
    float MAP_NUM_SQUARES_ROW = 256;
    float MAP_SQUARE_LENGTH =  MAP_LENGTH / MAP_NUM_SQUARES_ROW;

private:
    // used to create the terrain structure
    std::vector<glm::vec3> vertices, normals;
    std::vector<glm::vec2> textCoords;
    std::vector<unsigned int> indices;

    int numRows, numCols;

    float squareLength;

    void generatePlainVertices();
};