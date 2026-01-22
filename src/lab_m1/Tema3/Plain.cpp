#include "lab_m1/Tema3/Plain.h"

#include <random>
#include <iostream>

using namespace std;

Plain::~Plain()
{
}

Plain::Plain()
{
    this->numCols = MAP_NUM_SQUARES_ROW;
    this->numRows = MAP_NUM_SQUARES_ROW;

    this->squareLength = MAP_SQUARE_LENGTH;

    generatePlainVertices();
}

void Plain::generatePlainVertices()
{
    // generate the vertices for the terrain
    for (int i = 0; i < numCols + 1; i++) {
        for (int j = 0; j < numRows + 1; j++) {
            /*
            auto vertex = VertexFormat(glm::vec3(i * squareLength, 0, j * squareLength), // coords
                                        glm::vec3(0, 1, 0), // normal vector
                                        glm::vec2(float(i) / numCols, float(j) / numRows),// texture coords
                                        glm::vec3(0.2, 0.8, 0.2)); // color*/

            vertices.push_back(glm::vec3(i * squareLength, 0, j * squareLength));
            normals.push_back(glm::vec3(0, 1, 0));
            textCoords.push_back(glm::vec2(float(i) / numCols, float(j) / numRows));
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

std::vector<glm::vec3> Plain::getVertices()
{
    return this->vertices;
}

std::vector<unsigned int> Plain::getIndices()
{
    return this->indices;
}

std::vector<glm::vec3> Plain::getNormals()
{
    return this->normals;
}

std::vector<glm::vec2> Plain::getTextCoords()
{
    return this->textCoords;
}
