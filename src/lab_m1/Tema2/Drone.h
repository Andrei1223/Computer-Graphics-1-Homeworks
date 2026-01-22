#pragma once

#include "lab_m1/Tema2/Constants2.h"
#include "lab_m1/Tema2/3D_Camera.h"
#include "components/simple_scene.h"

class Drone {

public:
    Drone();
    ~Drone();

    Drone(Camera *camera);

    bool getIsPlayerDrone();
    float getRadius();

    void incrementPropellerAngle(float dAngle);
    float getPropellerAngle();

    void droneCollided();

    glm::vec3 getAngles();
    void incrementAngles(glm::vec3 dAngles);

    glm::vec3 getCurrentAngles();
    void incrementCurrentAngles(glm::vec3 dAngles);

    glm::vec3 moveOX(float deltaTime, float directionOx, float directionOy, float directionOz, bool change = true);
    glm::vec3 moveOZ(float deltaTime, float directionOx, float directionOy, float directionOz, bool change = true);

    glm::vec3 computeThirdPerson(glm::vec3 position);

    //glm::vec3 getDirection();

    static bool isAngleEqual(float angle1, float angle2);

    // static methods that are used to create the drone mesh
    static std::vector<VertexFormat> getVertices();
    static std::vector<unsigned int> getIndices();

    static glm::vec3 getPropellerPostion(int index);

    Camera *camera;

    float thrust, accelerationOx, accelerationOz;

private:

    glm::vec3 angles, velocity, currentAngles;
    float radius;

    // angles for the drone motors
    float propellerAngle;
    float propellerRotationSpeed;

    static std::vector<VertexFormat> vertices;
    static std::vector<unsigned int> indices;

    static std::vector<glm::vec3> propellerPosition;


    static void generateDroneVertices();
};