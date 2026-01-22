#pragma once

#include <vector>


#include "lab_m1/Tema2/Constants2.h"
#include "lab_m1/Tema2/Obstacle.h"
#include "components/simple_scene.h"


class House : public Obstacle{
public:

    House(float x, float y, float z, float height, float width);

    static void generateVertices();

    bool isCollision(float x, float y, float z, float radius) const override;

    static std::vector<VertexFormat> getVertices();
    static std::vector<unsigned int> getIndices();

protected:
    static std::vector<VertexFormat> vertices;
    static std::vector<unsigned int> indices;
};