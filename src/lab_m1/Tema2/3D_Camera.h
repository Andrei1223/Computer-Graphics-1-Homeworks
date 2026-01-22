#pragma once

#include "utils/glm_utils.h"
#include "utils/math_utils.h"
#include "lab_m1/Tema2/Constants2.h"

class Camera {
public:
    Camera()
    {
        position    = glm::vec3(0, 2, 5);
        forward     = glm::vec3(0, 0, -1);
        up          = glm::vec3(0, 1, 0);
        right       = glm::vec3(1, 0, 0);
        distanceToTarget = Constants2::THIRD_PERSON_DISTANCE;
        isFirstPerson = true;
    }

    Camera(const glm::vec3 &position, const glm::vec3 &center, const glm::vec3 &up)
    {
        Set(position, center, up);
    }

    ~Camera()
    { }

    // Update camera
    void Set(const glm::vec3 &position, const glm::vec3 &center, const glm::vec3 &up)
    {
        this->position = position;
        forward     = glm::normalize(center - position);
        right       = glm::cross(forward, up);
        this->up    = glm::cross(right, forward);
    }

    void ToggleViewMode()
    {
        if (isFirstPerson) {
            position = position - forward * distanceToTarget;
        } else {
            position = position + forward * distanceToTarget;
        }

        isFirstPerson = !isFirstPerson;
    }

    // function that returns the position of the drone
    glm::vec3 getDronePosition()
    {
        if (isFirstPerson) {
            return position - up * 0.15f;
        } else {
            return position + forward * distanceToTarget;
        }
    }

    void setDronePosition(glm::vec3 dronePosition)
    {
        if (isFirstPerson) {
            position = dronePosition + up * 0.15f;
        } else {
            position = dronePosition - forward * distanceToTarget;
        }
    }

    glm::vec3 TranslateForward(float distance, bool change = true, glm::vec3 dronePosition = Constants2::MAX_POS_NUMBER)
    {
        // check if it is wanted to update the camera position
        if (change) {
            // update the camera position
            position += forward * distance;
            return getDronePosition();
            //return position;
        } else { // don t update the position just return the new position

            if (dronePosition == Constants2::MAX_POS_NUMBER)
                return getDronePosition() + forward * distance;
            else
                return dronePosition + forward * distance;
        }
    }

    glm::vec3 TranslateUpward(float distance, bool change = true, glm::vec3 dronePosition = Constants2::MAX_POS_NUMBER)
    {
        if (change) {
            position += up * distance;
            //return position;
            return getDronePosition();
        } else {

            if (dronePosition == Constants2::MAX_POS_NUMBER)
                return getDronePosition() + up * distance;
            else
                return dronePosition + up * distance;
        }
    }

    glm::vec3 TranslateRight(float distance, bool change = true, glm::vec3 dronePosition = Constants2::MAX_POS_NUMBER)
    {
        glm::vec3 dir = glm::normalize(glm::vec3(right.x, 0, right.z));

        if (change) {
            position += dir * distance;
            return getDronePosition();
            //return position;
        } else {

            if (dronePosition == Constants2::MAX_POS_NUMBER)
                return getDronePosition() + dir * distance;
            else
                return dronePosition + dir * distance;
        }
    }

    void RotateFirstPerson_OX(float angle)
    {
        glm::vec4 aux = glm::rotate(glm::mat4(1.f), angle, right) * glm::vec4(forward, 0);
        forward = glm::normalize(glm::vec3(aux));
        up = glm::cross(right, forward);
    }

    void RotateFirstPerson_OY(float angle)
    {
        glm::vec4 aux = glm::rotate(glm::mat4(1.f), angle, glm::vec3(0, 1, 0)) * glm::vec4(forward, 0);
        forward = glm::normalize(glm::vec3(aux));

        aux = glm::rotate(glm::mat4(1.f), angle, glm::vec3(0, 1, 0)) * glm::vec4(right, 0);
        right = glm::normalize(glm::vec3(aux));

        up = glm::cross(right, forward);
    }

    void RotateFirstPerson_OZ(float angle)
    {
        // Rotește vectorii `right` și `up` în jurul axei `OZ`.
        glm::vec4 rotatedRight = glm::rotate(glm::mat4(1.f), angle, glm::vec3(0, 0, 1)) * glm::vec4(right, 0.0f);
        glm::vec4 rotatedUp = glm::rotate(glm::mat4(1.f), angle, glm::vec3(0, 0, 1)) * glm::vec4(up, 0.0f);

        // Actualizează vectorii `right` și `up`
        right = glm::normalize(glm::vec3(rotatedRight));
        up = glm::normalize(glm::vec3(rotatedUp));

        // `forward` rămâne neschimbat
    }

    void RotateThirdPerson_OX(float angle)
    {
        // TODO(student): Rotate the camera in third-person mode around
        // the OX axis. Use `distanceToTarget` as translation distance.
        position += forward * distanceToTarget;
        RotateFirstPerson_OX(angle);
        position -= forward * distanceToTarget;
    }

    void RotateThirdPerson_OY(float angle)
    {
        // TODO(student): Rotate the camera in third-person mode around
        // the OY axis.
        position += forward * distanceToTarget;
        RotateFirstPerson_OY(angle);
        position -= forward * distanceToTarget;
    }

    void RotateThirdPerson_OZ(float angle)
    {
        // TODO(student): Rotate the camera in third-person mode around
        // the OZ axis.
        position += forward * distanceToTarget;
        RotateFirstPerson_OZ(angle);
        position -= forward * distanceToTarget;
    }

    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(position, position + forward, up);
    }

    void Rotate_X(float angle)
    {
        if (isFirstPerson) {
            RotateFirstPerson_OX(angle);
        } else {
            RotateThirdPerson_OX(angle);
        }
    }

    void Rotate_Y(float angle)
    {
        if (isFirstPerson) {
            RotateFirstPerson_OY(angle);
        } else {
            RotateThirdPerson_OY(angle);
        }
    }

    void Rotate_Z(float angle)
    {
        if (isFirstPerson) {
            RotateFirstPerson_OZ(angle);
        } else {
            RotateThirdPerson_OZ(angle);
        }
    }

    glm::vec3 GetTargetPosition()
    {
        return position + forward * distanceToTarget;
    }

    bool getIsFirstPerson() {return isFirstPerson;}

public:
    float distanceToTarget;
    glm::vec3 position;
    glm::vec3 forward;
    glm::vec3 right;
    glm::vec3 up;

private:
    bool isFirstPerson;
};
