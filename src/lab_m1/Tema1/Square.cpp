#include "Square.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

// function that creates the meshes used for the terrain
Mesh* Square::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

// function that creates the tank mesh
Mesh* Square::CreateTank(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 upper_color,
    glm::vec3 lower_color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner + glm::vec3(width * 0.167f, 0, 0), lower_color), // 0
        VertexFormat(corner + glm::vec3(width * 0.834f, 0, 0), lower_color), // 1
        VertexFormat(corner + glm::vec3(width * 0.896f, height / 3, 0), lower_color), // 2
        VertexFormat(corner + glm::vec3(width, height / 3, 0), upper_color), // 3
        VertexFormat(corner + glm::vec3(width * 0.917f, height, 0), upper_color), // 4
        VertexFormat(corner + glm::vec3(width * 0.084f, height, 0), upper_color), // 5
        VertexFormat(corner + glm::vec3(0, height / 3, 0), upper_color), // 6
        VertexFormat(corner + glm::vec3(width * 0.104f, height / 3, 0), lower_color), // 7
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 
        // base trapezoid
        0, 1, 2,
        2, 7, 0,
        // upper trapezoid
        4, 5, 6,
        3, 4, 6

        };

    // circle parameters
    const int circleSegments = 30;
    float radius = width * 0.2f;
    glm::vec3 circleCenter = corner + glm::vec3(width / 2, height * 1.05f, 0);

    // Add center vertex for the circle
    vertices.push_back(VertexFormat(circleCenter, upper_color));
    int centerIndex = vertices.size() - 1;

    // add vertices around the circle
    for (int i = 0; i < circleSegments; ++i) {
        float angle = 2.0f * M_PI * i / circleSegments;
        glm::vec3 point = circleCenter + glm::vec3(cos(angle) * radius, sin(angle) * radius, 0);
        vertices.push_back(VertexFormat(point, upper_color));

        // add indices to form the triangle fan for the circle
        if (i > 0) {
            indices.push_back(centerIndex);
            indices.push_back(centerIndex + i);
            indices.push_back(centerIndex + i + 1);
        }
    }    

    indices.push_back(centerIndex);
    indices.push_back(centerIndex + circleSegments);
    indices.push_back(centerIndex + 1);

    square->InitFromData(vertices, indices);
    return square;
}

// function that creates projectile mesh
Mesh* Square::CreateProjectile(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices;

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices;

    // circle parameters
    const int circleSegments = 15;
    float radius = width * 0.2f;
    glm::vec3 circleCenter = corner;

    // add center vertex for the circle
    vertices.push_back(VertexFormat(circleCenter, color));
    int centerIndex = vertices.size() - 1;

    // add vertices around the circle
    for (int i = 0; i < circleSegments; ++i) {
        float angle = 2.0f * M_PI * i / circleSegments;
        glm::vec3 point = circleCenter + glm::vec3(cos(angle) * radius, sin(angle) * radius, 0);
        vertices.push_back(VertexFormat(point, color));

        // add indices to form the triangle fan for the circle
        if (i > 0) {
            indices.push_back(centerIndex);
            indices.push_back(centerIndex + i);
            indices.push_back(centerIndex + i + 1);
        }
    }    

    indices.push_back(centerIndex);
    indices.push_back(centerIndex + circleSegments);
    indices.push_back(centerIndex + 1);

    square->InitFromData(vertices, indices);
    return square;
}