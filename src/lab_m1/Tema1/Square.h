#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace Square
{
    Mesh* CreateSquare(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill);
    Mesh* CreateTank(const std::string &name, glm::vec3 leftBottomCorner, float weight, float height, glm::vec3 upper_color, glm::vec3 lower_color);
    Mesh* CreateProjectile(const std::string &name, glm::vec3 leftBottomCorner, float weight, float height, glm::vec3 color);
}
