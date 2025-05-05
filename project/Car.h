#pragma once
#include "GL_utilities.h"
#include "MicroGlut.h"
#include <math.h>
#include "LittleOBJLoader.h"
#include "objects/RenderObject.h"
#include <chrono>

class Car : public RenderObject {
    Model* model;
    GLfloat rotation{0.0f};
    vec3 position = {120.0f, 0.0f, 120.0f};
    vec3 forwardDirection = {0.0f, 0.0f, 1.0f};
    double forwardSpeed{20}; // distance per second
    double turnSpeed{2 * M_PI / 2}; // radians per second
    bool exploding{false};
    float timeCounter = 0.0;
    std::chrono::_V2::steady_clock::time_point explosionStartTime;

public:

    [[deprecated("Only use this if you will use another constructor before object use")]]
    Car() {};

    void SetSpeed(double distancePerSecond){
        forwardSpeed = distancePerSecond;
    }

    bool isExploding() const{
        return exploding;
    }

    void setExploding() {
        exploding = true;
        explosionStartTime = std::chrono::steady_clock::now();
    }

    void stopExploding() {
        exploding = false;
    }

    void SetTimeCounter(float t){
        timeCounter = t;
    }

    void IncreaseTimeCounter(float t){
        timeCounter += t;
    }

    float GetTimeCounter(){
        return timeCounter;
    }

    float TimeElapsed(){
        auto now = std::chrono::steady_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - explosionStartTime).count();
        return elapsed;
    }

    std::chrono::_V2::steady_clock::time_point getExplosionStartTime() const {
        return explosionStartTime;
    }

    Car(Model* const  model, vec3 const position, vec3 const color, Shader const mainShader, Shader const shadowShader) 
    : model{model}, position{position}, RenderObject(model, T(position.x, position.y, position.z), mainShader, shadowShader, color) 
    {}

    vec3 GetForwardDirection(){
        return forwardDirection;
    }

    GLfloat GetRotation(){
        return rotation;
    }

    vec3 GetFront(){
        return position + vec3(cos(-rotation + M_PI / 2), 0 , sin(-rotation + M_PI / 2));
    }

    vec3 GetPosition() const {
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

    void SetRotation(double angleRad){
        forwardDirection = Ry(angleRad) * vec3{0, 0, 1};
        rotation = angleRad;
    }

    void Render(){
        updateMTVMatrix(T(GetPosition().x, GetPosition().y, GetPosition().z) * Ry(GetRotation()));
        RenderObject::Render();
    }

    void RenderNoTexture(){
        updateMTVMatrix(T(GetPosition().x, GetPosition().y, GetPosition().z) * Ry(GetRotation()));
        RenderObject::RenderNoTexture();
    }

};