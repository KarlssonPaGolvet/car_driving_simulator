#pragma once    // Ensure the header is only included once during compilation

#include "GL_utilities.h"               // OpenGL helper functions
#include "MicroGlut.h"                  // Lightweight GLUT wrapper
#include <math.h>                       // Math functions 
#include "LittleOBJLoader.h"            // Model loading 
#include "objects/RenderObject.h"       // Base class for renderable objects
#include "objects/CollisionObject.h"    // Base class for collision objects
#include <chrono>                       // Time utilities

// Represents a controllable car in the simulation
class Car : public RenderObject, public CollisionObject {
    Model* model;                                             // Pointer to the car's model
    GLfloat rotation{0.0f};                                   // Current rotation
    vec3 position = {120.0f, 0.0f, 120.0f};                   // Car's world position
    vec3 forwardDirection = {0.0f, 0.0f, 1.0f};               // Car forward direction
    double forwardSpeed{20};                                  // Movement speed 
    double turnSpeed{2 * M_PI / 2};                           // Turning speed 
    bool exploding{false};                                    // Flag for explosion state
    float timeCounter = 0.0;                                  // Time for explosion effects
    std::chrono::steady_clock::time_point explosionStartTime; // Time when explosion started

public:
    // Default constructor
    [[deprecated("Only use this if you will use another constructor before object use")]]
    Car();

    // Main constructor
    Car(Model* model, vec3 position, vec3 color, Shader mainShader, Shader shadowShader);

    // Movement and rotation
    void SetSpeed(double distancePerSecond);          // Set the forward speed
    void MoveForward(std::chrono::milliseconds time); // Move the car forward 
    void Turn(std::chrono::milliseconds time);        // Turn the car left or right
    void SetRotation(double angleRad);                // Set car's orientation to a specific rotation angle 

    // Explosions
    bool isExploding() const;                                            // Check if the car is currently exploding
    void setExploding();                                                 // Mark car as exploding and start explosion timer
    void stopExploding();                                                // End the explosion
    void SetTimeCounter(float t);                                        // Set the explosion animation timer
    void IncreaseTimeCounter(float t);                                   // Increase the explosion animation timer
    float GetTimeCounter();                                              // Get value of the explosion animation timer
    float TimeElapsed();                                                 // Get the time since the explosion started
    std::chrono::steady_clock::time_point getExplosionStartTime() const; // Get the explosion start time

    // Positions and directions
    vec3 GetForwardDirection();                      // Get the forward direction vector
    GLfloat GetRotation();                           // Get the rotation angle
    vec3 GetFront();                                 // Get the position of the front of the car
    vec3 GetPosition() const;                        // Get the car's position
    void SetPosition(float x, float y, float z);     // Set the car's position

    // Models
    void SetModel(Model* newModel);                  // Assign a new 3D model to the car
    Model* GetModel();                               // Get the model pointer

    // Rendering
    void Render();                                   // Render the car with lighting and textures
    void RenderNoTexture();                          // Render the car without textures
};
