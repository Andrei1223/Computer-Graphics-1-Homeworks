#include "lab_m1/Tema2/Drone.h"

#include <iostream>

std::vector<unsigned int> Drone::indices;
std::vector<VertexFormat> Drone::vertices;

std::vector<glm::vec3> Drone::propellerPosition;

Drone::Drone() {}

Drone::~Drone() { delete camera;}

Drone::Drone(Camera *camera)
{
    this->camera = camera;
    this->radius = Constants2::DRONE_RADIUS;

    this->angles = glm::vec3(0, M_PI, 0);
    this->currentAngles = this->angles;

    this->accelerationOx = 0;
    this->accelerationOz = 0;

    // generate only once all the vertices
    if (vertices.size() == 0) {
        generateDroneVertices();
    }

    this->propellerAngle = 0;
    this->propellerRotationSpeed = 3.0f;
}

glm::vec3 Drone::moveOX(float deltaTime, float directionOx, float directionOy, float directionOz, bool change)
{    
    float aux = 0.05f;

    // move up or down(gravity or thrust)
    if (directionOx == 0 && directionOz == 0) {
        aux = 0.2f;
    }
        

    if (change) {
        // update the position of the drone
        camera->TranslateUpward(aux * thrust * deltaTime);
        camera->TranslateForward(directionOx * thrust * deltaTime);

    } else {
        auto pos = camera->TranslateUpward(aux * thrust * deltaTime, false);

        return camera->TranslateForward(directionOx * thrust * deltaTime, false, pos);
    }

    return camera->getDronePosition();
}

glm::vec3 Drone::moveOZ(float deltaTime, float directionOx, float directionOy, float directionOz, bool change)
{
    float aux = 0.05f;

    if (directionOx == 0 && directionOz == 0) {
        aux = 0.2f;
    }

    if (change) {
        // update the position of the drone
        camera->TranslateUpward(aux * thrust * deltaTime);
        camera->TranslateRight(directionOz * thrust * deltaTime);
        /*
        camera->position = camera->position + camera->up * aux * thrust * deltaTime + 
                            camera->right * directionOz * thrust * deltaTime;*/
    } else {

        auto pos = camera->TranslateUpward(aux * thrust * deltaTime, false);
        return camera->TranslateRight(directionOz * thrust * deltaTime, false, pos);
        /*
        return camera->position + (camera->up * aux + 
                                  camera->right * directionOz
                                  ) * thrust * deltaTime;*/
    }

    return camera->getDronePosition();
}


glm::vec3 Drone::getAngles() {return this->angles;}
glm::vec3 Drone::getCurrentAngles() {return currentAngles;}

void Drone::incrementAngles(glm::vec3 dAngles) {this->angles += dAngles;}
void Drone::incrementCurrentAngles(glm::vec3 dAngles) {this->currentAngles += dAngles;}

// function used to compare 2 float numbers with an error EPSILON
bool Drone::isAngleEqual(float angle1, float angle2)
{
    return (abs(angle1 - angle2) < Constants2::EPSILON);
}

void Drone::incrementPropellerAngle(float dAngle)
{
    this->propellerAngle += dAngle;
}

float Drone::getPropellerAngle() { return propellerAngle; }

// fucntion used only by the player drone
void Drone::droneCollided()
{
    // reverse the drone direction
    if (camera->getIsFirstPerson()) {
        camera->position - camera->up * 0.15f;
    } else {
        camera->position + camera->forward * Constants2::THIRD_PERSON_DISTANCE;
    }
}

// TODO delete this function
glm::vec3 Drone::computeThirdPerson(glm::vec3 position)
{
    return position + camera->forward * Constants2::THIRD_PERSON_DISTANCE;
}

float Drone::getRadius()
{
    return radius;
}

std::vector<VertexFormat> Drone::getVertices()
{
    return vertices;
}

std::vector<unsigned int> Drone::getIndices()
{
    return indices;
}


glm::vec3 Drone::getPropellerPostion(int index) { return propellerPosition[index]; }


// function that creates the vertices and the indices to drwa the drone
void Drone::generateDroneVertices()
{
    float LENGTH = 1.0f;
    float HEIGHT = 0.05f;
    glm::vec3 color = Constants2::DRONE_COLOR;

    /*
        front left side of the drone
    */
    // A = 0
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, 0, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // B = 1
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, 0, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // C = 2
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // D = 3
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    /*
        back right side of the drone
    */
    // E = 4
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, 0, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // F = 5
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, 0, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // G = 6
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // H = 7
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    /*
        front right side of the drone
    */
    // I = 8
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, 0, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // J = 9
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, 0, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // K = 10
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, HEIGHT, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // L = 11
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, HEIGHT, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    /*
        back left side of the drone
    */
    // M = 12
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, 0, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // N = 13
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, 0, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // O = 14
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, HEIGHT, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // P = 15
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, HEIGHT, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    /*
        points for the cubes
    */
    // Q = 16
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2 + HEIGHT, HEIGHT, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // R = 17
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2 + HEIGHT, HEIGHT, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // S = 18
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2 - HEIGHT, HEIGHT, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // T = 19
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2 - HEIGHT, HEIGHT, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));





    // U = 20
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT, -LENGTH / 2 + HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // V = 21
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT, -LENGTH / 2 + HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // W = 22
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT, LENGTH / 2 - HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // X = 23
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT/ 2, HEIGHT, LENGTH / 2 - HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 24
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, HEIGHT * 2, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 25
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2, HEIGHT * 2, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 26
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2 + HEIGHT, HEIGHT * 2, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 27
    vertices.push_back(VertexFormat(glm::vec3(-LENGTH / 2 + HEIGHT, HEIGHT * 2, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // 28
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2 - HEIGHT, HEIGHT * 2, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 29
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, HEIGHT * 2, HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));
    
    // 30
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2, HEIGHT * 2, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 31
    vertices.push_back(VertexFormat(glm::vec3(LENGTH / 2 - HEIGHT, HEIGHT * 2, -HEIGHT / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 32
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT * 2, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 33
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT * 2, LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 34
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT * 2, LENGTH / 2 - HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 35
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT/ 2, HEIGHT * 2, LENGTH / 2 - HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 36
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT * 2, -LENGTH / 2 + HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 37
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT * 2, -LENGTH / 2 + HEIGHT),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 38 - H
    vertices.push_back(VertexFormat(glm::vec3(HEIGHT / 2, HEIGHT * 2, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));

    // 39 - G
    vertices.push_back(VertexFormat(glm::vec3(-HEIGHT / 2, HEIGHT * 2, -LENGTH / 2),
                                    glm::vec3(0.2, 0.8, 0.2),
                                    color));


    /*
        save cube center
    */
    propellerPosition.push_back(glm::vec3(-LENGTH / 2 + HEIGHT / 2, HEIGHT * 2, 0));
    propellerPosition.push_back(glm::vec3(LENGTH / 2 - HEIGHT / 2, HEIGHT * 2, 0));
    propellerPosition.push_back(glm::vec3(0, HEIGHT * 2, LENGTH / 2 - HEIGHT / 2));
    propellerPosition.push_back(glm::vec3(0, HEIGHT * 2, -LENGTH / 2 + HEIGHT / 2));

    /*
        first shape
    */


    // front left side
    indices.push_back('A' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('C' - 'A');

    indices.push_back('B' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('C' - 'A');


    // back right side
    indices.push_back('E' - 'A');
    indices.push_back('F' - 'A');
    indices.push_back('G' - 'A');

    indices.push_back('F' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back('G' - 'A');

    // connect the 2 sides
    // up
    indices.push_back('C' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back('G' - 'A');

    indices.push_back('D' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back('G' - 'A');

    // down
    indices.push_back('A' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('F' - 'A');

    indices.push_back('F' - 'A');
    indices.push_back('E' - 'A');
    indices.push_back('A' - 'A');

    // right side
    indices.push_back('D' - 'A');
    indices.push_back('B' - 'A');
    indices.push_back('F' - 'A');

    indices.push_back('F' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back('D' - 'A');

    // left side
    indices.push_back('C' - 'A');
    indices.push_back('A' - 'A');
    indices.push_back('E' - 'A');

    indices.push_back('E' - 'A');
    indices.push_back('G' - 'A');
    indices.push_back('C' - 'A');

    /*
        second shape
    */

    // front right side
    indices.push_back('I' - 'A');
    indices.push_back('J' - 'A');
    indices.push_back('K' - 'A');

    indices.push_back('J' - 'A');
    indices.push_back('L' - 'A');
    indices.push_back('K' - 'A');


    // back left side
    indices.push_back('M' - 'A');
    indices.push_back('N' - 'A');
    indices.push_back('P' - 'A');

    indices.push_back('P' - 'A');
    indices.push_back('O' - 'A');
    indices.push_back('M' - 'A');

    // connect the 2 sides
    // up
    indices.push_back('K' - 'A');
    indices.push_back('L' - 'A');
    indices.push_back('P' - 'A');

    indices.push_back('P' - 'A');
    indices.push_back('O' - 'A');
    indices.push_back('K' - 'A');

    // down
    indices.push_back('I' - 'A');
    indices.push_back('J' - 'A');
    indices.push_back('N' - 'A');

    indices.push_back('N' - 'A');
    indices.push_back('M' - 'A');
    indices.push_back('I' - 'A');

    // right side
    indices.push_back('L' - 'A');
    indices.push_back('J' - 'A');
    indices.push_back('N' - 'A');

    indices.push_back('N' - 'A');
    indices.push_back('P' - 'A');
    indices.push_back('L' - 'A');

    // left side
    indices.push_back('K' - 'A');
    indices.push_back('I' - 'A');
    indices.push_back('M' - 'A');

    indices.push_back('M' - 'A');
    indices.push_back('O' - 'A');
    indices.push_back('K' - 'A');

    /*
        make the cubes
    */

    // first cube

    // first face
    indices.push_back('R' - 'A');
    indices.push_back('O' - 'A');
    indices.push_back(24);

    indices.push_back(24);
    indices.push_back(27);
    indices.push_back('R' - 'A');

    // second face
    indices.push_back('P' - 'A');
    indices.push_back('O' - 'A');
    indices.push_back(24);

    indices.push_back(24);
    indices.push_back(25);
    indices.push_back('P' - 'A');

    // third face
    indices.push_back('Q' - 'A');
    indices.push_back('R' - 'A');
    indices.push_back(27);

    indices.push_back(27);
    indices.push_back(26);
    indices.push_back('Q' - 'A');

    // forth face
    indices.push_back('Q' - 'A');
    indices.push_back('P' - 'A');
    indices.push_back(25);

    indices.push_back(25);
    indices.push_back(26);
    indices.push_back('Q' - 'A');

    // second cube

    // first face
    indices.push_back('K' - 'A');
    indices.push_back('T' - 'A');
    indices.push_back(28);

    indices.push_back(28);
    indices.push_back(29);
    indices.push_back('K' - 'A');

    // second face
    indices.push_back('L' - 'A');
    indices.push_back('K' - 'A');
    indices.push_back(29);

    indices.push_back(29);
    indices.push_back(30);
    indices.push_back('L' - 'A');

    // third face
    indices.push_back('S' - 'A');
    indices.push_back('L' - 'A');
    indices.push_back(30);

    indices.push_back(30);
    indices.push_back(31);
    indices.push_back('S' - 'A');

    // fourth face
    indices.push_back('T' - 'A');
    indices.push_back('S' - 'A');
    indices.push_back(31);

    indices.push_back(31);
    indices.push_back(28);
    indices.push_back('T' - 'A');


    // third cube

    // first face
    indices.push_back('C' - 'A');
    indices.push_back('D' - 'A');
    indices.push_back(33);

    indices.push_back(33);
    indices.push_back(32);
    indices.push_back('C' - 'A');

    // second face
    indices.push_back('D' - 'A');
    indices.push_back('W' - 'A');
    indices.push_back(34);

    indices.push_back(34);
    indices.push_back(33);
    indices.push_back('D' - 'A');

    // third face
    indices.push_back('W' - 'A');
    indices.push_back('X' - 'A');
    indices.push_back(35);

    indices.push_back(35);
    indices.push_back(34);
    indices.push_back('W' - 'A');

    // fourth face
    indices.push_back('C' - 'A');
    indices.push_back('X' - 'A');
    indices.push_back(35);

    indices.push_back(35);
    indices.push_back(32);
    indices.push_back('C' - 'A');

    // fourth cube

    // first face
    indices.push_back('V' - 'A');
    indices.push_back('U' - 'A');
    indices.push_back(37);

    indices.push_back(37);
    indices.push_back(36);
    indices.push_back('V' - 'A');

    // second face
    indices.push_back('U' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back(38);

    indices.push_back(38);
    indices.push_back(37);
    indices.push_back('U' - 'A');

    // third face
    indices.push_back('G' - 'A');
    indices.push_back('H' - 'A');
    indices.push_back(38);

    indices.push_back(38);
    indices.push_back(39);
    indices.push_back('G' - 'A');

    // fourth face
    indices.push_back('V' - 'A');
    indices.push_back('G' - 'A');
    indices.push_back(39);

    indices.push_back(39);
    indices.push_back(36);
    indices.push_back('V' - 'A');

}
