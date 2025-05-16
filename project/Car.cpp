#include "Car.h"

// Default constructor
Car::Car() {}

// Main constructor
Car::Car(Model* model, vec3 position, vec3 color, Shader mainShader, Shader shadowShader)
    : model{model}, position{position},
      RenderObject(model, T(position.x, position.y, position.z), mainShader, shadowShader, color),
      CollisionObject(CreateCollisionShape(model))
{
    MoveCollision(position.x, position.z);
}

// Set the forward speed
void Car::SetSpeed(double distancePerSecond) {
    forwardSpeed = distancePerSecond;
}

// Move the car forward 
void Car::MoveForward(std::chrono::milliseconds time) {
    vec3 const diff = forwardDirection * forwardSpeed * static_cast<double>(time.count()) / 1000; 
    position += diff;
    this->MoveCollision(diff.x, diff.z);
}

// Turn the car left or right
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

// Set car's orientation to a specific rotation angle 
void Car::SetRotation(double angleRad) {
    forwardDirection = Ry(angleRad) * vec3{0, 0, 1};
    rotation = angleRad;
}

// Check if the car is currently exploding
bool Car::isExploding() const {
    return exploding;
}

// Mark car as exploding and start explosion timer
void Car::setExploding() {
    exploding = true;
    explosionStartTime = std::chrono::steady_clock::now();
}

// End the explosion
void Car::stopExploding() {
    exploding = false;
}

// Set the explosion animation timer
void Car::SetTimeCounter(float t) {
    timeCounter = t;
}

// Increase the explosion animation timer
void Car::IncreaseTimeCounter(float t) {
    timeCounter += t;
}

// Get value of the explosion animation timer
float Car::GetTimeCounter() {
    return timeCounter;
}

// Get the time since the explosion started
float Car::TimeElapsed() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - explosionStartTime).count();
    return elapsed;
}

// Get the explosion start time
std::chrono::steady_clock::time_point Car::getExplosionStartTime() const {
    return explosionStartTime;
}

// Get the forward direction vector
vec3 Car::GetForwardDirection() {
    return forwardDirection;
}

// Get the rotation angle
GLfloat Car::GetRotation() {
    return rotation;
}

// Get the position of the front of the car
vec3 Car::GetFront() {
    return position + vec3(cos(-rotation + M_PI / 2), 0 , sin(-rotation + M_PI / 2));
}

// Get the car's position
vec3 Car::GetPosition() const {
    return position;
}

// Set the car's position
void Car::SetPosition(float x, float y, float z) {
    this->MoveCollision(x - position.x, z - position.z);
    position = vec3(x, y, z);
}

// Assign a new 3D model to the car
void Car::SetModel(Model* newModel) {
    model = newModel;
}

// Get the model pointer
Model* Car::GetModel() {
    return model;
}

// Render the car with lighting and textures
void Car::Render() {
    updateMTVMatrix(T(position.x, position.y, position.z) * Ry(rotation));
    RenderObject::Render();
}

// Render the car without textures
void Car::RenderNoTexture() {
    updateMTVMatrix(T(position.x, position.y, position.z) * Ry(rotation));
    RenderObject::RenderNoTexture();
}
