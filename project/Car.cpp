#include "Car.h"

// --- Constructor Definitions ---

// Default constructor (marked deprecated in header, only for placeholder use)
Car::Car() {}

// Main constructor: initializes model, position, color, and shaders
Car::Car(Model* model, vec3 position, vec3 color, Shader mainShader, Shader shadowShader)
    : model{model}, position{position},
      RenderObject(model, T(position.x, position.y, position.z), mainShader, shadowShader, color),
      CollisionObject(CreateCollisionShape(model))
{
    MoveCollision(position.x, position.z);
}

// --- Movement & Speed Control ---

// Set the forward speed
void Car::SetSpeed(double distancePerSecond) {
    forwardSpeed = distancePerSecond;
}

// Move the car forward by time-dependent distance
void Car::MoveForward(std::chrono::milliseconds time) {
    vec3 const diff = forwardDirection * forwardSpeed * static_cast<double>(time.count()) / 1000; 
    position += diff;
    this->MoveCollision(diff.x, diff.z);
}

// Turn the car left/right based on elapsed time
void Car::Turn(std::chrono::milliseconds time) {
    double const angle = turnSpeed * static_cast<double>(time.count()) / 1000;
    rotation += angle;

    // Keep rotation within [-2π, 2π]
    if (rotation > 2 * M_PI) rotation -= 2 * M_PI;
    else if (rotation < -2 * M_PI) rotation += 2 * M_PI;

    // Update the direction vector accordingly
    forwardDirection = Ry(angle) * forwardDirection;
    this->RotateCollision(angle);
}

// Set car's orientation to a specific rotation angle (radians)
void Car::SetRotation(double angleRad) {
    forwardDirection = Ry(angleRad) * vec3{0, 0, 1};
    rotation = angleRad;
}

// --- Explosion Handling ---

// Check if the car is currently in an explosion state
bool Car::isExploding() const {
    return exploding;
}

// Mark car as exploding and start the explosion timer
void Car::setExploding() {
    exploding = true;
    explosionStartTime = std::chrono::steady_clock::now();
}

// End the explosion state
void Car::stopExploding() {
    exploding = false;
}

// Manually set the internal explosion animation timer
void Car::SetTimeCounter(float t) {
    timeCounter = t;
}

// Add to the explosion animation timer
void Car::IncreaseTimeCounter(float t) {
    timeCounter += t;
}

// Get the current value of the explosion animation timer
float Car::GetTimeCounter() {
    return timeCounter;
}

// Return the number of milliseconds since the explosion started
float Car::TimeElapsed() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - explosionStartTime).count();
    return elapsed;
}

// Get the stored explosion start timestamp
std::chrono::steady_clock::time_point Car::getExplosionStartTime() const {
    return explosionStartTime;
}

// --- State Getters and Setters ---

// Return current forward direction vector
vec3 Car::GetForwardDirection() {
    return forwardDirection;
}

// Return current rotation angle in radians
GLfloat Car::GetRotation() {
    return rotation;
}

// Get position in the front of the car (used for collision detection)
vec3 Car::GetFront() {
    return position + vec3(cos(-rotation + M_PI / 2), 0 , sin(-rotation + M_PI / 2));
}

// Get current position in world space
vec3 Car::GetPosition() const {
    return position;
}

// Set the car's position directly
void Car::SetPosition(float x, float y, float z) {
    this->MoveCollision(x - position.x, z - position.z);
    position = vec3(x, y, z);
}

// Assign a new 3D model to the car
void Car::SetModel(Model* newModel) {
    model = newModel;
}

// Get the current model pointer
Model* Car::GetModel() {
    return model;
}

// --- Rendering ---

// Render the car with lighting and textures
void Car::Render() {
    updateMTVMatrix(T(position.x, position.y, position.z) * Ry(rotation));
    RenderObject::Render();
}

// Render the car without textures (e.g. for depth-only shadow passes)
void Car::RenderNoTexture() {
    updateMTVMatrix(T(position.x, position.y, position.z) * Ry(rotation));
    RenderObject::RenderNoTexture();
}
