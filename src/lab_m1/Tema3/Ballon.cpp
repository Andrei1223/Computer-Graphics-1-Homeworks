#include "lab_m1/Tema3/Ballon.h"

Ballon::Ballon(glm::vec3 center, float trajectoryRadius, float velocity, float delta, Texture2D *texture)
{
    this->trajectoryRadius = trajectoryRadius;
    this->center = center;
    this->velocity = velocity;
    this->delta = delta;
    this->texture = texture;
}

Ballon::~Ballon()
{

}

Texture2D* Ballon::getTexture() {return texture;}


glm::vec3 Ballon::getSpherePosition()
{
    return center + glm::vec3(0, 3.0f, 0);
}

glm::vec3 Ballon::getBasePositioon()
{
    return center + glm::vec3(0, BASE_HEIGHT / 2.0f, 0);
}

glm::vec3 Ballon::move(float deltaTime)
{
    float time = Engine::GetElapsedTime();

    // x and z define a circular motion in the horizontal plane
    center.x = trajectoryRadius * glm::cos(velocity * (time + delta));
    center.z = trajectoryRadius * glm::sin(velocity * (time + delta));

    // y defines a sinusoidal motion in the vertical axis
    center.y += deltaTime * 0.7f * glm::sin(0.6f * (time + delta));

    return center;
}

glm::vec3 Ballon::getSidePosition(int index)
{
    float auxOX, auxOZ;

    switch (index) {
    case 0:
        auxOX = -BASE_LEN_OX / 2 + SIDE_LEN_OX / 2;
        auxOZ = -BASE_LEN_OZ / 2 + SIDE_LEN_OZ / 2;
        break;
    case 1:
        auxOX = BASE_LEN_OX / 2 - SIDE_LEN_OX / 2;
        auxOZ = -BASE_LEN_OZ / 2 + SIDE_LEN_OZ / 2;
        break;
    case 2:
        auxOX = BASE_LEN_OX / 2 - SIDE_LEN_OX / 2;
        auxOZ = BASE_LEN_OZ / 2 - SIDE_LEN_OZ / 2;
        break;
    case 3:
        auxOX = -BASE_LEN_OX / 2 + SIDE_LEN_OX / 2;
        auxOZ = BASE_LEN_OZ / 2 - SIDE_LEN_OZ / 2;
        break;
    }

    return center + glm::vec3(auxOX, BASE_HEIGHT + SIDE_HEIGHT / 2, auxOZ);
}
