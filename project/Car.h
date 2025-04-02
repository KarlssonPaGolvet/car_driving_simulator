#include "GL_utilities.h"
#include "MicroGlut.h"
#include <math.h>
#include "LittleOBJLoader.h"
class Car{
    Model* model;
    GLfloat rotation{0.0f};
    vec3 position = {0.0f, 0.0f, 0.0f};
    vec3 forwardDirection = {0.0f, 0.0f, 1.0f};

public:

    vec3 GetForwardDirection(){
        return forwardDirection;
    }

    GLfloat GetRotation(){
        return rotation;
    }

    vec3 GetPosition(){
        return position;
    }

    void SetModel(Model* newModel){
        model = newModel;
    }

    Model* GetModel() {
        return model;
    }

    void MoveForward(float distance){
        position += distance * forwardDirection;
    }

    void Turn(float angle){
        rotation += angle;
        if (rotation > 2*M_PI){
            rotation -= 2*M_PI;
        } else if (rotation < -2*M_PI){
            rotation += 2*M_PI;
        }
        forwardDirection = Ry(angle) * forwardDirection;
    }

};