#pragma once

#include "lab_m1/Tema2/Constants2.h"
#include "lab_m1/Tema2/3D_Camera.h"

#define POS_EPSILON 0.05f

#define ANGLE_EPSILON 0.001f

class Frame {

public:
    glm::vec3 position;
    float angleOX, angleOY, angleOZ;

    Frame(glm::vec3 position, float angleOX, float angleOY, float angleOZ)
    {
        this->position = position;
        this->angleOX = angleOX;
        this->angleOY = angleOY;
        this->angleOZ = angleOZ;
    }

    /*
        function that checks if 2 frames are very similar
        it compares all their values with a given epsilon
    */
    bool equals(Frame &f)
    {
        glm::vec3 dPosition = glm::abs(this->position - f.position);

        // compare movement
        if (dPosition.x > POS_EPSILON)
            return false;
        if (dPosition.y > POS_EPSILON)
            return false;
        if (dPosition.z > POS_EPSILON)
            return false;

        float dOX = glm::abs(this->angleOX - f.angleOX);

        if (dOX > ANGLE_EPSILON)
            return false;

        float dOY = glm::abs(this->angleOY - f.angleOY);

        if (dOY > ANGLE_EPSILON)
            return false;

        float dOZ = glm::abs(this->angleOZ - f.angleOZ);

        if (dOZ > ANGLE_EPSILON)
            return false;
        
        return true;
    }

};