#pragma once

#include "utils/glm_utils.h"
#include "components/simple_scene.h"

#define BASE_HEIGHT 0.4f
#define BASE_LEN_OX 0.8f
#define BASE_LEN_OZ 0.5f

#define SIDE_HEIGHT 0.9f
#define SIDE_LEN_OX 0.07f
#define SIDE_LEN_OZ 0.07f

using namespace std;

class Ballon {
public:

    Ballon(glm::vec3 center, float trajectoryRadius, float velocity, float delta, Texture2D *texture);
    ~Ballon();

    glm::vec3 move(float deltaTime);

    Texture2D *getTexture();

    glm::vec3 getSpherePosition();
    glm::vec3 getBasePositioon();
    glm::vec3 getSidePosition(int index);

private:
    glm::vec3 center;
    float trajectoryRadius, velocity, delta;
    Texture2D *texture;
};