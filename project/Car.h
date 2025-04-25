#include "GL_utilities.h"
#include "MicroGlut.h"
#include <math.h>
#include "LittleOBJLoader.h"
#include <chrono>

class Car{
    Model* model;
    GLfloat rotation{0.0f};
    vec3 position = {120.0f, 0.0f, 120.0f};
    vec3 forwardDirection = {0.0f, 0.0f, 1.0f};
    double forwardSpeed{20}; // distance per second
    double turnSpeed{2 * M_PI / 2}; // radians per second

public:

    vec3 GetForwardDirection(){
        return forwardDirection;
    }

    GLfloat GetRotation(){
        return rotation;
    }

    vec3 GetFront(){
        return position + vec3(cos(-rotation + M_PI / 2), 0 , sin(-rotation + M_PI / 2));
    }

    vec3 GetPosition(){
        return position;
    }

    void SetPosition(float const x, float const y, float const z){
        position.x = x;
        position.y = y;
        position.z = z;
    }

    void SetModel(Model* newModel){
        model = newModel;
    }

    Model* GetModel() {
        return model;
    }

    void MoveForward(std::chrono::milliseconds time){
        position +=  forwardDirection * forwardSpeed * static_cast<double>(time.count()) / 1000;
    }

    void Turn(std::chrono::milliseconds time){
        rotation += turnSpeed * static_cast<double>(time.count()) / 1000;
        if (rotation > 2*M_PI){
            rotation -= 2*M_PI;
        } else if (rotation < -2*M_PI){
            rotation += 2*M_PI;
        }
        forwardDirection = Ry(turnSpeed * static_cast<double>(time.count()) / 1000) * forwardDirection;
    }

};