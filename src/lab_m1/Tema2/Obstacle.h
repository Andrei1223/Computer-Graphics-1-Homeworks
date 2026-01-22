#pragma once

#include <vector>


#include "lab_m1/Tema2/Constants2.h"
#include "components/simple_scene.h"


class Obstacle {
public:

    virtual ~Obstacle() {}

    virtual bool isCollision(float x, float y, float z, float radius) const = 0;

    float x, y, z;
    float height, width;
};