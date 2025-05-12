#pragma once

// Includes OpenGL utility headers and basic libraries
#include "GL_utilities.h"               // OpenGL helper functions
#include "MicroGlut.h"                  // Lightweight GLUT wrapper
#include <math.h>                       // Math functions (used for PI, cos, sin, etc.)
#include "LittleOBJLoader.h"            // Model loading (OBJ format)
#include "objects/RenderObject.h"       // Base class for renderable objects
#include "objects/CollisionObject.h"    // Base class for collision objects
#include <chrono>                       // Time utilities for animations and explosion timing

// Represents a controllable car in the simulation.
// Inherits from RenderObject to gain rendering capabilities.
// Inherits from CollisionObject to gain collision capabilities
class Car : public RenderObject, public CollisionObject {
    Model* model;                                             // Pointer to the car's 3D model
    GLfloat rotation{0.0f};                                   // Current rotation in radians (Y-axis)
    vec3 position = {120.0f, 0.0f, 120.0f};                   // Car's world position (default spawn point)
    vec3 forwardDirection = {0.0f, 0.0f, 1.0f};               // Unit vector indicating direction car is facing
    double forwardSpeed{20};                                  // Movement speed (units per second)
    double turnSpeed{2 * M_PI / 2};                           // Turning speed (radians per second)
    bool exploding{false};                                    // Flag for explosion animation state
    float timeCounter = 0.0;                                  // Time accumulator for explosion effects
    std::chrono::steady_clock::time_point explosionStartTime; // Timestamp when explosion started

public:
    // Default constructor, only to be used if overwritten by another constructor before use
    [[deprecated("Only use this if you will use another constructor before object use")]]
    Car();

    // Full constructor: initializes position, color, shaders, and model
    Car(Model* model, vec3 position, vec3 color, Shader mainShader, Shader shadowShader);

    // --- Control & State ---
    void SetSpeed(double distancePerSecond);                             // Change forward movement speed
    bool isExploding() const;                                            // Returns whether the car is exploding
    void setExploding();                                                 // Start explosion state (starts timer)
    void stopExploding();                                                // Stop explosion state
    void SetTimeCounter(float t);                                        // Set explosion time counter manually
    void IncreaseTimeCounter(float t);                                   // Increment explosion time counter
    float GetTimeCounter();                                              // Return explosion timer value
    float TimeElapsed();                                                 // Get elapsed milliseconds since explosion start
    std::chrono::steady_clock::time_point getExplosionStartTime() const; // Get explosion start time

    // --- Position & Direction ---
    vec3 GetForwardDirection();                      // Returns the current forward direction
    GLfloat GetRotation();                           // Returns rotation in radians
    vec3 GetFront();                                 // Returns a point in the front of the car
    vec3 GetPosition() const;                        // Returns current position
    void SetPosition(float x, float y, float z);     // Set new position directly
    void SetModel(Model* newModel);                  // Assign a new model
    Model* GetModel();                               // Get current model

    // --- Movement & Rotation ---
    void MoveForward(std::chrono::milliseconds time); // Move forward based on time passed
    void Turn(std::chrono::milliseconds time);        // Turn based on time passed (left/right steering)
    void SetRotation(double angleRad);                // Set exact rotation in radians

    // --- Rendering ---
    void Render();                                   // Render with textures and lighting
    void RenderNoTexture();                          // Render without texture (e.g. shadow map pass)
};
