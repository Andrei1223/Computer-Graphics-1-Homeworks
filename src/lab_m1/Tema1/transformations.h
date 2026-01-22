#pragma once

#include "utils/glm_utils.h"


namespace transform2D
{
    // translation matrix
    inline glm::mat3 Translate(float translateX, float translateY)
    {
        return
        glm::transpose(
            glm::mat3(
                1, 0, translateX, 
                0, 1, translateY, 
                0, 0, 1)
        ); 
    }

    inline glm::mat3 Forfecare(float a_x, float a_y, float b_x, float b_y)
    {
        return 
        glm::transpose(
            glm::mat3( 
                1, 0, 0,
                (b_y - a_y) / (b_x - a_x),  1, 0,
                0, 0, 1)
        ); 

    }

    // scaling matrix
    inline glm::mat3 Scale(float scaleX, float scaleY)
    {
        return
        glm::transpose(
            glm::mat3(
                scaleX, 0, 0, 
                0, scaleY, 0, 
                0, 0, 1)
        );
    }

    // rotation matrix
    inline glm::mat3 Rotate(float radians)
    {

        return
        glm::transpose(
            glm::mat3(
                cos(radians), -sin(radians), 0, 
                sin(radians), cos(radians), 0, 
                0, 0, 1)
        );
    }
}   // namespace transform2D
