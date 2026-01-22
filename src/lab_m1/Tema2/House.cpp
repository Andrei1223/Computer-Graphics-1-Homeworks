#include "lab_m1/Tema2/House.h"

#include <iostream>

using namespace std;

vector<VertexFormat> House::vertices;
vector<unsigned int> House::indices;

House::House(float x, float y, float z, float height, float width)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->height = height;
    this->width = width;
}

void House::generateVertices()
{
    float length_ox = 1.0f;
    float length_oz = 1.0f;
    float length_oy = 1.0f;

    // A
    glm::vec3 point = glm::vec3(-length_ox / 2.0f, 0, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // B
    point = glm::vec3(length_ox / 2.0f, 0, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // C
    point = glm::vec3(length_ox / 2.0f, 0, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // D
    point = glm::vec3(-length_ox / 2.0f, 0, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // E
    point = glm::vec3(-length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // F
    point = glm::vec3(length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // G
    point = glm::vec3(length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // H
    point = glm::vec3(-length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_BASE_COLOR));

    // I
    point = glm::vec3(0, length_oy, 0);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_TOP_COLOR));



    // K
    point = glm::vec3(-length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_TOP_COLOR));

    // L
    point = glm::vec3(length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_TOP_COLOR));

    // M
    point = glm::vec3(length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_TOP_COLOR));

    // N
    point = glm::vec3(-length_ox / 2.0f, length_oy * Constants2::HOUSE_BASE_HEIGHT, -length_oz / 2.0f);
    House::vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::HOUSE_TOP_COLOR));


    // draw the base
    indices.push_back('A' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('C' - 'A');

    indices.push_back('C' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('A' - 'A');

    // first side face
    indices.push_back('B' - 'A');
    indices.push_back('C' - 'A');
    indices.push_back('G' - 'A');

    indices.push_back('G' - 'A');
    indices.push_back('F' - 'A');
    indices.push_back('B' - 'A');

    // second side face
    indices.push_back('A' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('F' - 'A');

    indices.push_back('F' - 'A');
    indices.push_back('E' - 'A');
    indices.push_back('A' - 'A');

    // third side face
    indices.push_back('C' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('H' - 'A');

    indices.push_back('H' - 'A');
    indices.push_back('G' - 'A');
    indices.push_back('C' - 'A');

    // fourth side face
    indices.push_back('A' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('H' - 'A');

    indices.push_back('H' - 'A');
    indices.push_back('E' - 'A');
    indices.push_back('A' - 'A');

    // make the top of the house
    indices.push_back('J' - 'A');
    indices.push_back('K' - 'A');
    indices.push_back('I' - 'A');

    indices.push_back('K' - 'A');
    indices.push_back('L' - 'A');
    indices.push_back('I' - 'A');

    indices.push_back('L' - 'A');
    indices.push_back('M' - 'A');
    indices.push_back('I' - 'A');

    indices.push_back('M' - 'A');
    indices.push_back('J' - 'A');
    indices.push_back('I' - 'A');
}

bool House::isCollision(float x, float y, float z, float radius) const
{
    float dx = this->x - x;
    float dz = this->z - z;
    float distance = std::sqrt(dx * dx + dz * dz);

    // check collision with the base of the house
    if (y < this->y + this->height * Constants2::HOUSE_BASE_HEIGHT) {
        if (y < this->y)
            return false;

        // Check if the sphere overlaps the rectangular base
        float half_width = this->width / 2.0f;
        if (std::abs(dx) <= half_width + radius && std::abs(dz) <= half_width + radius)
            return true;

        return false;
    }

    // check collision witht the top of the house
    if (this->y + this->height * Constants2::HOUSE_BASE_HEIGHT <= y && 
        y <= this->y + this->height) {

        float pyramid_base_width = this->width;
        float pyramid_top_height = this->y + this->height; // Apex of the pyramid
        float pyramid_base_height = this->y + this->height * Constants2::HOUSE_BASE_HEIGHT; // Base of the pyramid
        float pyramid_height = pyramid_top_height - pyramid_base_height;

        // if the sphere's top is above the pyramid, no collision
        if (y + radius > pyramid_top_height)
            return false;

        // projection of the sphere's center onto the pyramid's vertical axis
        float projection_on_axis = y - pyramid_base_height;

        // below the pyramid base
        if (projection_on_axis < 0) {
            float half_base_width = pyramid_base_width / 2.0f;
            if (distance <= half_base_width + radius)
                return true;
            return false;
        }

        // inside the pyramid s height
        if (projection_on_axis <= pyramid_height) {
            // calculate width of pyramid at this height
            float pyramid_width_at_projection = (pyramid_base_width / 2.0f) * 
                                                ((pyramid_height - projection_on_axis) / pyramid_height);

            // check if the sphere is within the projected width
            if (distance <= pyramid_width_at_projection + radius) {
                return true;
            }
                
        }
    }

    return false;
}

vector<VertexFormat> House::getVertices()
{
    return vertices;
}

vector<unsigned int> House::getIndices()
{
    return indices;
}
