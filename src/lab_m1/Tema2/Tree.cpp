
#include "lab_m1/Tema2/Tree.h"

#include <iostream>

std::vector<VertexFormat> Tree::vertices;
std::vector<unsigned int> Tree::indices;

Tree::Tree(float x, float y, float z, float height, float width)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->height = height;
    this->width = width;

    for (int i = 0; i < Constants2::TREE_CONE_NUMBER; i++) {
        baseCilinderHeights.push_back(y + getBaseHeight(height, i));
        cilinderRadius.push_back(getRadius(width, i));
    }
}

std::vector<VertexFormat> Tree::getVertices() {return vertices;};
std::vector<unsigned int> Tree::getIndices() {return indices;};

float Tree::getRadius(int width, int index)
{
    return width * 0.5f * (Constants2::TREE_CONE_NUMBER - index) * 1.0f / Constants2::TREE_CONE_NUMBER;
}

float Tree::getTopHeight(int height, int index)
{
    float diff = (1 - Constants2::TREE_BASE_HEIGHT_RATION) / Constants2::TREE_CONE_NUMBER;
    if (index < Constants2::TREE_CONE_NUMBER - 1) {
        return height * (Constants2::TREE_BASE_HEIGHT_RATION + diff * (index + 1)) * 1.05f;
    } else {
        return height * (Constants2::TREE_BASE_HEIGHT_RATION + diff * (index + 1));
    }
}

float Tree::getBaseHeight(int height, int index)
{
    float diff = (1 - Constants2::TREE_BASE_HEIGHT_RATION) / Constants2::TREE_CONE_NUMBER;
    return height * (Constants2::TREE_BASE_HEIGHT_RATION + diff * index);
}

/*
    function that checks if an object collided with the current obstacle
*/
bool Tree::isCollision(float x, float y, float z, float radius) const
{
    // check collision with the base of the tree
    if (y < Constants2::TREE_BASE_HEIGHT * this->height + this->y) {
        // check is the sphere is under the tree
        if (y < this->y)
            return false;

        float dx = x - this->x;
        float dz = z - this->z;
        float lateralDistance = std::sqrt(dx * dx + dz * dz);
        float base_radius = Constants2::TREE_BASE_RADIUS * this->width;

        if (lateralDistance > radius + base_radius) {
            return false;
        }
        return true;
    }

    float dx = this->x - x;
    float dz = this->z - z;
    float distance_to_axis = std::sqrt(dx * dx + dz * dz);

    for (int i = 0; i < Constants2::TREE_CONE_NUMBER; i++) {
        float cone_base_radius = cilinderRadius[i];
        float cone_top_height = getTopHeight(this->height, i);
        float cone_base_height = getBaseHeight(this->height, i);
        float cone_height = cone_top_height - cone_base_height;

        if (y - radius > cone_top_height)
            continue;

        float projection_on_axis = y - baseCilinderHeights[i];

        // below base
        if (projection_on_axis <= 0.01f) {
            if (distance_to_axis < cone_base_radius + radius + 0.001f)
                return true;
            continue;
        }

        // inside cone
        if (projection_on_axis <= cone_height) { 
            float cone_radius_at_projection = cone_base_radius * 
                (cone_height - projection_on_axis) / cone_height;
            if (distance_to_axis < cone_radius_at_projection + radius + 0.001f)
                return true;
        }
    }

    return false;
}


void Tree::generateVertices()
{
    // create the base of the tree
    int num_points = 30;
    float radius = Constants2::TREE_BASE_RADIUS;
    float base_height = Constants2::TREE_BASE_HEIGHT;

    /*
        add the vertices to create the cylinder
    */

    // add vertices around the circle
    for (int i = 0; i < num_points; i++) {
        float angle = 2.0f * M_PI * i / num_points;

        glm::vec3 point = glm::vec3(cos(angle) * radius, 0, sin(angle) * radius);
        vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::TREE_BASE_COLOR));

        point = glm::vec3(cos(angle) * radius, base_height, sin(angle) * radius);
        vertices.push_back(VertexFormat(point, glm::vec3(1, 0, 0), Constants2::TREE_BASE_COLOR));
    }

    /*
        add the indices for each triangle
    */
    for (int i = 0; i < num_points - 1; i++) {
        indices.push_back(2 * i); // down point
        indices.push_back(2 * i + 1); // up point
        indices.push_back(2 * i + 2); // next down point

        indices.push_back(2 * i + 1); // up point
        indices.push_back(2 * i + 3); // next up point
        indices.push_back(2 * i + 2); // next down point
    }

    float last_position = num_points - 1;

    indices.push_back(2 * last_position); // down point
    indices.push_back(2 * last_position + 1); // up point
    indices.push_back(0); // next down point

    indices.push_back(2 * last_position + 1); // up point
    indices.push_back(1); // next up point
    indices.push_back(0); // next down point

    /*
        create the 4 cones that are on top of the cylinder
    */
    int num = Constants2::TREE_CONE_NUMBER;
    float top_height;

    for (int j = 0; j < num; j++) {
        // Cone properties
        float radius = getRadius(1, j);
        float base_height = getBaseHeight(1, j);
        float top_height = getTopHeight(1, j);

        glm::vec3 centerPoint = glm::vec3(0, base_height, 0);
        vertices.push_back(VertexFormat(centerPoint, glm::vec3(1, 0, 0), Constants2::TREE_TOP_COLOR));

        int baseCenterIndex = vertices.size() - 1;

        // Apex vertex
        glm::vec3 apexPoint = glm::vec3(0, top_height, 0);
        vertices.push_back(VertexFormat(apexPoint, glm::vec3(1, 0, 0), Constants2::TREE_TOP_COLOR));

        int apex_index = vertices.size() - 1;

        // Generate base vertices
        std::vector<int> base_indices;
        for (int i = 0; i < num_points; i++) {
            float angle = 2.0f * M_PI * i / num_points;

            glm::vec3 base_point = glm::vec3(cos(angle) * radius, base_height, sin(angle) * radius);
            Tree::vertices.push_back(VertexFormat(base_point, glm::vec3(1, 0, 0), Constants2::TREE_TOP_COLOR));

            base_indices.push_back(vertices.size() - 1);
        }

        // TODO add 2 middle points for a better aproximation

        float firstHeight = base_height + (top_height - base_height) / 3.0f;
        float firstRadius = radius * 2.0f / 3.0f;
        float secondHeight = base_height + 2.0f * (top_height - base_height) / 3.0f;
        float secondRadius = radius * 1.0f / 3.0f;

        // Create indices for cone faces with midpoints
        for (int i = 0; i < num_points; i++) {
            int next_i = (i + 1) % num_points;
            int prev_i = (i - 1);
            if (prev_i == -1)
                prev_i = num_points - 1;
            float angle = 2.0f * M_PI * i / num_points;

            // add the first midpoint
            glm::vec3 midpoint = glm::vec3(cos(angle) * firstRadius, firstHeight, sin(angle) * firstRadius);

            vertices.push_back(VertexFormat(midpoint, glm::vec3(1, 0, 0), Constants2::TREE_TOP_COLOR));
            int firstIndex = Tree::vertices.size() - 1;

            // add the second midpoint
            midpoint = glm::vec3(cos(angle) * secondRadius, secondHeight, sin(angle) * secondRadius);

            vertices.push_back(VertexFormat(midpoint, glm::vec3(1, 0, 0), Constants2::TREE_TOP_COLOR));
            int secondIndex = Tree::vertices.size() - 1;


            indices.push_back(base_indices[next_i]);
            indices.push_back(base_indices[i]);
            indices.push_back(firstIndex);

            // Second triangle: Midpoint to first base vertex and second base vertex
            indices.push_back(firstIndex - 2);
            indices.push_back(firstIndex);
            indices.push_back(base_indices[i]);

            indices.push_back(firstIndex - 2);
            indices.push_back(firstIndex);
            indices.push_back(secondIndex - 2);

            
            indices.push_back(secondIndex - 2);
            indices.push_back(secondIndex);
            indices.push_back(firstIndex);

            indices.push_back(secondIndex - 2);
            indices.push_back(secondIndex);
            indices.push_back(apex_index);
        }
    }
}
