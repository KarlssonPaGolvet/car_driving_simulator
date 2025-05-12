// This file contains the main application logic, OpenGL initializations,
// shader setup, input handling, and rendering for the driving simulator project.

#include "GL_utilities.h"           // Utility functions for working with OpenGL.
#include "MicroGlut.h"              // Minimal GLUT-like functionality for context/window creation.
#include <math.h>                   // Standard math library.
#include <chrono>                   // Used for time calculations.
#if defined(__GNUC__) && (__GNUC__ >= 12)
#include <format>                   // C++20 formatting support (conditionally included).
#endif
#define MAIN
#include "LittleOBJLoader.h"        // Loads OBJ 3D models.
#include "LoadTGA.h"                // Loads TGA textures.
#include "VectorUtils4.h"           // Utility functions for 3D vector and matrix operations.
#include "Car.h"                    // Player-controlled car class.
#include "AICar.h"                  // AI-controlled car class.
#include "Map.h"                    // World map representation.
#include "my-stbtt/my-stbtt-lib.h"  // TrueType font rendering support.
#include "CollisionHandler.h"       // Manages collision detection.
#include "objects/Building.h"       // Building object representation.
#include <iostream>                 // Standard C++ IO stream library.

// Projection boundaries and camera frustum parameters
#define near 1.0
#define far 500.0
#define right 0.5
#define left -0.5
#define top 0.5
#define bottom -0.5

// Size of the ground tile grid in world units
#define kGroundSize 120.0f

// Global instance of the CollisionHandler, used to manage collision boundaries and checks.
CollisionHandler collisionHandler;

// Function declaration for game logic updates, called with elapsed time since last frame.
void gameUpdate(std::chrono::milliseconds deltaTime);

// Direction of the sunlight (used in lighting calculations)
vec3 sunDirection{1.0f, 1.0f, -1.0f};
// Color of the sunlight (orange tint)
vec3 sunColor{1.0f, 0.5f, 0.0f};

// Projection matrix for 3D rendering with perspective
GLfloat projectionMatrix[] = {
	2.0f * near / (right - left), 0.0f, (right + left) / (right - left), 0.0f,
	0.0f, 2.0f * near / (top - bottom), (top + bottom) / (top - bottom), 0.0f,
	0.0f, 0.0f, -(far + near) / (far - near), -2 * far * near / (far - near),
	0.0f, 0.0f, -1.0f, 0.0f
};

// Initial view matrix setup: positioned at (24,10,0), looking at origin, with Y up
mat4 lookAtMatrix = lookAt(
	24.0f, 10.0f, 0.0f,   // Eye position
	0.0f, 10.0f, 0.0f,    // Look-at target
	0.0f, 1.0f, 0.0f      // Up direction
);

// Vertex positions for a triangle used in instanced particle rendering
GLfloat instancing_vertices[] = {
    -0.5f, -0.5f, 0.0f,  // Bottom left vertex
    -0.5f,  0.5f, 0.0f,  // Top left vertex
     0.5f, -0.5f, 0.0f   // Bottom right vertex
};

// Vertex Array Object ID for instanced rendering
unsigned int instanceVertexArrayObjID;

// Pointer to the player-controlled car
Car* playerCar;

// Global map instance containing terrain, roads, and buildings
Map map;

// Ground and skybox models
Model *ground, *skybox;

// Transformation matrices used for various objects
mat4 rot, rot2, trans, total;

// Transformation matrix specifically for the skybox
mat4 skyMatrix;

// Shader program handles
GLuint program;              // Main shader
GLuint skyProgram;           // Skybox shader
GLuint shadowProgram;        // Shadow rendering shader
GLuint debugDepthMapProgram; // Shader for debugging the shadow depth map
GLuint instancingProgram;	 // Shader program used for instanced rendering

// Texture IDs
GLuint myTex;                // Placeholder for general texture
GLuint skyTex;               // Skybox texture
GLuint InstancingTex;        // Texture ID used for instancing

/*
Function that draws the environment by rendering the map.
*/
void drawEnvironment() {
	map.Render();
}

/*
Function that sets up collision boundaries for the game world and for each building on the map.
*/
void createCollision() {
	// Adds a border around the playable area to prevent cars from leaving the map.
	collisionHandler.AddBorder(-4, -4, 232, 232);

	map.RegisterBuildingsCollision(&collisionHandler);
	// // Iterates over the entire map grid to set collision boxes for buildings based on their type and rotation.
	// for (uint x = 0; x < map.GetWidth(); ++x) {
	// 	for (uint y = 0; y < map.GetHeight(); ++y) {
	// 		NodeType node = map.GetNode(x, y);

	// 		// Depending on the node type, assign a bounding rectangle to the collision handler.
	// 		if (node == BUILDING_1) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 5.5, y * 12 + 5.5, x * 12 + 5.5, y * 12 - 6);
	// 		} else if (node == BUILDING_1_2) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 5.5, y * 12 + 5.5, x * 12 + 6, y * 12 - 5.5);
	// 		} else if (node == BUILDING_1_3) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 5.5, y * 12 + 6, x * 12 + 5.5, y * 12 - 5.5);
	// 		} else if (node == BUILDING_1_4) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 6, y * 12 + 5.5, x * 12 + 5.5, y * 12 - 5.5);
	// 		} else if (node == BUILDING_2 || node == BUILDING_2_2 || node == BUILDING_2_3 || node == BUILDING_2_4) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 4, y * 12 + 4, x * 12 + 4, y * 12 - 4);
	// 		} else if (node == BUILDING_3) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 5, y * 12 + 5.5, x * 12 + 7, y * 12 - 4);
	// 		} else if (node == BUILDING_3_2) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 4, y * 12 + 5, x * 12 + 5.5, y * 12 - 7);
	// 		} else if (node == BUILDING_3_3) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 7, y * 12 + 4, x * 12 + 5, y * 12 - 5.5);
	// 		} else if (node == BUILDING_3_4) {virtual void Rotate(float const dr){
    //     return;
    // };
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 5.5, y * 12 + 7, x * 12 + 4, y * 12 - 5);
	// 		} else if (node == BUILDING_4 || node == BUILDING_4_2 || node == BUILDING_4_3 || node == BUILDING_4_4) {
	// 			collisionHandler.AddCollisionRectangle(x * 12 - 4, y * 12 + 4, x * 12 + 4, y * 12 - 4);
	// 		}
	// 	}
	// }
}

// Variables for shadow rendering
GLuint depthMap, depthMapFBO;             // Texture and framebuffer object for shadow depth map
GLuint shadWidth{8192}, shadHeight{4096}; // Shadow map resolution

// Bitmap fonts used for debugging and UI
stbfont *debugFont, *timerFont, *startScreenFont;

// List of AI-controlled cars in the game
std::vector<AICar*> otherCars;

/*
Function to initialize and load all models, textures, shaders, and map data
*/
void init(void)
{
	std::srand(1024);
    unsigned int vertexBufferObjID;

    // Initialize TrueType fonts for various debug and UI elements
    my_stbtt_init();
    debugFont = my_stbtt_initfont("../common/my-stbtt/pdfonts/qumpellkano12.ttf", 50.0);
    timerFont = my_stbtt_initfont("../common/my-stbtt/pdfonts/halt.ttf", 50.0);
    my_stbtt_set_color(1, 0, 0);
    startScreenFont = my_stbtt_initfont("../common/my-stbtt/pdfonts/linux-libertine.ttf", 50.0);

    // Load map data from file
    map.LoadMapFromFile("map1.map");


    // Load skybox model
    skybox = LoadModel("skybox/skyboxfull.obj");

    // Load skybox texture
    LoadTGATextureSimple("skybox/SkyBoxFull.tga", &skyTex);

    // Print OpenGL driver information
    dumpInfo();

    // Set background clear color
    glClearColor(0.2,0.2,0.5,0);
    printError("GL inits");

    // Load and compile shader programs
    program = loadShaders("project.vert", "project.frag");
    instancingProgram = loadShaders("billboard-instancing.vert", "billboard-instancing.frag");
    printError("init shader");

    // Set up particle rendering
    glUseProgram(instancingProgram);
    glGenVertexArrays(1, &instanceVertexArrayObjID);
    glBindVertexArray(instanceVertexArrayObjID);

    // Generate buffer and upload vertex data for particles
    glGenBuffers(1, &vertexBufferObjID);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObjID);
    glBufferData(GL_ARRAY_BUFFER, 9*sizeof(GLfloat), instancing_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(glGetAttribLocation(program, "in_Position"), 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(glGetAttribLocation(program, "in_Position"));

    // Load texture for particles
    LoadTGATextureSimple("star1.tga", &InstancingTex);

    // Set shader uniforms
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
    glUniform1i(glGetUniformLocation(program, "texUnit"), 0); // Texture unit 0

    // Load shaders for shadow and debug rendering
    debugDepthMapProgram = loadShaders("project-debugDepthMap.vert", "project-debugDepthMap.frag");
    printError("init debug shader");

    shadowProgram = loadShaders("project-shadow.vert", "project-shadow.frag");
    printError("init shadow shader");

    // Generate framebuffer and depth map texture for shadows
    glGenFramebuffers(1, &depthMapFBO);
    printError("shadow frame buffer creation");

    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, shadWidth, shadHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    printError("shadow depth map");

    // Configure shadow framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) printf("framebuffer failed");
    printError("shadow frame buffer configuration");

    // Load and compile shaders for skybox
    skyProgram = loadShaders("project-sky.vert", "project-sky.frag");
    printError("init sky shader");

    glUniformMatrix4fv(glGetUniformLocation(skyProgram, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
    glUniform1i(glGetUniformLocation(skyProgram, "texUnit"), 0);

    glActiveTexture(GL_TEXTURE0);

    // Create map node textures, assign shaders, and render objects
    map.CreateNodes();
    map.SetMainShader(program, "in_Position", "in_Normal", "inTexCoord", "mdlMatrix", "color", "texUnitYes");
    map.SetShadowShader(shadowProgram, "in_Position", "mdlMatrix");
    map.CreateRenderObjects();


    // Initialize collision rectangles for the map
    createCollision();

    // Set up main and shadow shader configurations for car rendering
    Shader mainShader;
    mainShader.program = program;
    mainShader.vertexVariableName = "in_Position";
    mainShader.normalVariableName = "in_Normal";
    mainShader.texCoordVariableName = "inTexCoord";
    mainShader.mtvMatrixVariableName = "mdlMatrix";
    mainShader.colorVariableName = "color";
    mainShader.textureToggleVariableName = "texUnitYes";

    Shader shadowShader;
    shadowShader.program = shadowProgram;
    shadowShader.vertexVariableName = "in_Position";
    shadowShader.mtvMatrixVariableName = "mdlMatrix";

    // Instantiate the player's car
    playerCar = new Car(LoadModel("car/Car-Model/Car.obj"), vec3(120, 0, 120), vec3(1, 0, 0), mainShader, shadowShader);

    // Instantiate AI-controlled cars
    for (int i{0}; i < 10; i++){
		AICar*const newAICar = new AICar(LoadModel("car/Car-Model/Car.obj"), &map, 20, mainShader, shadowShader); 
		otherCars.push_back(newAICar);
		collisionHandler.AddAICollisionObject(newAICar);
	}

    // Start repeating timer
    glutRepeatingTimer(2);

    printError("init arrays");
}

// Game state flags
bool debugMode{false};          // Enables debug camera and controls
bool debugShadowMap{false};     // Enables shadow map visualization
bool gameRunning{false};        // Indicates if the game is currently running
bool paused{false};             // Indicates if the game is paused
bool onStart{true};             // Indicates if the game is on the start screen
bool dead{true};                // Indicates if the player is dead

// Time tracking
std::chrono::time_point start_time = std::chrono::high_resolution_clock::now();  // Marks the initial game time
std::chrono::milliseconds inGameTimeSinceStart_ms = static_cast<std::chrono::milliseconds>(0);  // Time since game start

/*
Toggles the debug mode on or off. When enabling debug mode, the game stops running.
*/
void toggleDebugMode(){
	debugMode = !debugMode;
	if (debugMode)
		gameRunning = false;
}

// Flags to prevent continuous activation when holding down keys
bool debugWasPressedLastFrame{false};          // Tracks if the debug toggle key was pressed in the last frame
bool debugShadowMapWasPressedLastFrame{false}; // Tracks if the shadow map debug toggle key was pressed in the last frame
bool pauseWasPressedLastFrame{false};          // Tracks if the pause key was pressed in the last frame
bool startWasPressedLastFrame{false};          // Tracks if the start key was pressed in the last frame
bool difficultyWasPressedLastFrame{false};     // Tracks if the difficulty change key was pressed in the last frame

// Text strings for the start screen.
const char* StartString1 = "Welcome to the Driving";
const char* StartString2 = "Simulator.";
const char* StartString3 = "Press SPACE to start";
const char* StartString4 = "Difficulty: Easy"; // This will update dynamically as difficulty changes

/*
Renders the start screen with welcome message and instructions.
*/
void drawStartScreen() {
	my_stbtt_set_color(1, 1, 1);  // Set font color to white
	my_stbtt_print(50, 200, StartString1, startScreenFont);  // Line 1
	my_stbtt_print(50, 240, StartString2, startScreenFont);  // Line 2
	my_stbtt_print(50, 300, StartString3, startScreenFont);  // Line 3
	my_stbtt_print(50, 360, StartString4, startScreenFont);  // Line 4 (difficulty level)
}

/*
Function that controls movement in the program
*/
void checkKeys(std::chrono::milliseconds deltaTime) 
{
	// Toggle debug mode with '.' key
	if (glutKeyIsDown('.')){
		if (!debugWasPressedLastFrame)
		{
			toggleDebugMode();
		}
		debugWasPressedLastFrame = true;
	}
	else
	{
		debugWasPressedLastFrame = false;
	}

	// Pause or resume the game with 'p' key
	if (glutKeyIsDown('p'))
	{
		if (!pauseWasPressedLastFrame && !onStart)
		{
			gameRunning = !gameRunning;
			paused = !paused;
		}
		pauseWasPressedLastFrame = true;
	}else{
		pauseWasPressedLastFrame = false;	
	}

	// Start the game from the start screen with spacebar
	if (glutKeyIsDown(' '))
	{
		if (!startWasPressedLastFrame && !gameRunning && !paused && onStart)
		{
			gameRunning = !gameRunning;
			dead = false;
		}
		startWasPressedLastFrame = true;
	}else{
		startWasPressedLastFrame = false;	
	}

	// Toggle debug shadow map rendering with 't'
	if (glutKeyIsDown('t'))
	{
		if (!debugShadowMapWasPressedLastFrame)
		{
			debugShadowMap = !debugShadowMap;
		}
		debugShadowMapWasPressedLastFrame = true;
	}else{
		debugShadowMapWasPressedLastFrame = false;	
	}

	if(debugMode){
		// Debug camera movement and rotation

		if (glutKeyIsDown('w')) // Move camera forward
			lookAtMatrix = T(0, 0, 0.4) * lookAtMatrix;

		if (glutKeyIsDown('a')) // Move camera left
			lookAtMatrix = T(0.4, 0, 0) * lookAtMatrix;

		if (glutKeyIsDown('s')) // Move camera backward
			lookAtMatrix = T(0, 0, -0.4) * lookAtMatrix;

		if (glutKeyIsDown('d')) // Move camera right
			lookAtMatrix = T(-0.4, 0, 0) * lookAtMatrix;

		if (glutKeyIsDown(GLUT_KEY_UP)) // Move camera up
			lookAtMatrix = T(0, -0.4, 0) * lookAtMatrix;

		if (glutKeyIsDown(GLUT_KEY_DOWN)) // Move camera down
			lookAtMatrix = T(0, 0.4, 0) * lookAtMatrix;

		if (glutKeyIsDown(GLUT_KEY_LEFT)) // Rotate camera left around Y-axis
			lookAtMatrix = Ry(-M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown(GLUT_KEY_RIGHT)) // Rotate camera right around Y-axis
			lookAtMatrix = Ry(M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown('x')) // Rotate camera down around X-axis
			lookAtMatrix = Rx(-M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown('<')) // Rotate camera up around X-axis
			lookAtMatrix = Rx(M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown('z')) // Rotate camera clockwise around Z-axis
			lookAtMatrix = Rz(-M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown('c')) // Rotate camera counter-clockwise around Z-axis
			lookAtMatrix = Rz(M_PI/200) * lookAtMatrix;

		if (glutKeyIsDown('n')) // Advance one frame in debug mode
			gameUpdate(deltaTime);

	} else {
		// Game mode

		if (!gameRunning && !paused && onStart){
			// Allow difficulty selection using arrow keys on start screen

			if (glutKeyIsDown(GLUT_KEY_LEFT)) {
				if (!difficultyWasPressedLastFrame) {
					if (strcmp("Difficulty: Easy", StartString4) == 0) {
						StartString4 = "Difficulty: Hard";
						playerCar->SetSpeed(60);
					} else if (strcmp("Difficulty: Medium", StartString4) == 0) {
						StartString4 = "Difficulty: Easy";
						playerCar->SetSpeed(20);
					} else if (strcmp("Difficulty: Hard", StartString4) == 0) {
						StartString4 = "Difficulty: Medium";
						playerCar->SetSpeed(40);
					}
					difficultyWasPressedLastFrame = true;
				}
			}
			else if (glutKeyIsDown(GLUT_KEY_RIGHT)) {
				if (!difficultyWasPressedLastFrame) {
					if (strcmp("Difficulty: Easy", StartString4) == 0) {
						StartString4 = "Difficulty: Medium";
						playerCar->SetSpeed(40);
					} else if (strcmp("Difficulty: Medium", StartString4) == 0) {
						StartString4 = "Difficulty: Hard";
						playerCar->SetSpeed(60);
					} else if (strcmp("Difficulty: Hard", StartString4) == 0) {
						StartString4 = "Difficulty: Easy";
						playerCar->SetSpeed(20);
					}
					difficultyWasPressedLastFrame = true;
				}
			} else {
				difficultyWasPressedLastFrame = false;
			}
		}
		
		// Control car steering
		if (glutKeyIsDown('a')) // Turn left
			playerCar->Turn(deltaTime);
			
		if (glutKeyIsDown('d')) // Turn right
			playerCar->Turn(-deltaTime);

		// Update camera to follow the car
		vec3 offset = vec3(40.0f, 25.0f, 0.0f); // Camera offset from car
		vec3 cameraPosition = playerCar->GetPosition() + offset;
		vec3 up = vec3(0.0f, 1.0f, 0.0f);
		lookAtMatrix = lookAt(cameraPosition, playerCar->GetPosition(), up);
	}
}

/*
Function handling explosions
*/
int count = 200; // Number of explosion particles to render
void explode(vec3 position, Car* const car)
{
    // Disable depth testing so particles aren't hidden behind geometry
    glDisable(GL_DEPTH_TEST);

    // Enable blending to allow transparency effects in explosion
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Standard alpha blending

    // Set texture unit for instanced rendering shader
    glUniform1i(glGetUniformLocation(instancingProgram, "tex"), 0); // Texture unit 0

    // Advance the explosion animation timer for this car
    car->IncreaseTimeCounter(0.016); // Roughly 1 frame at 60 FPS

    // Send the time value to the shader to control animation
    glUniform1f(glGetUniformLocation(instancingProgram, "time"), car->GetTimeCounter());

    // Translate the explosion to appear at the car's position, slightly raised above ground
    mat4 translation = T(position.x, 1, position.z);

    // Extract the rotation part from the camera's lookAt matrix
    mat4 rotation = mat4(
        lookAtMatrix.m[0], lookAtMatrix.m[1], lookAtMatrix.m[2], 0,
        lookAtMatrix.m[4], lookAtMatrix.m[5], lookAtMatrix.m[6], 0,
        lookAtMatrix.m[8], lookAtMatrix.m[9], lookAtMatrix.m[10], 0,
        0, 0, 0, 1
    );

    // Final transformation matrix for the explosion particles
    mat4 worldMatrix = translation * rotation;

    // Send transformation matrices to the instancing shader
    glUniformMatrix4fv(glGetUniformLocation(instancingProgram, "myMatrix"), 1, GL_TRUE, worldMatrix.m);
    glUniformMatrix4fv(glGetUniformLocation(instancingProgram, "projMatrix"), 1, GL_TRUE, projectionMatrix);
    glUniformMatrix4fv(glGetUniformLocation(instancingProgram, "lookAtMatrix"), 1, GL_TRUE, lookAtMatrix.m);

    // Bind the texture and vertex array for the explosion particles
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, InstancingTex);
    glBindVertexArray(instanceVertexArrayObjID);

    // Draw the explosion as 200 instanced triangles (fire particles)
    glDrawArraysInstanced(GL_TRIANGLES, 0, 3, count);

    // Restore OpenGL state
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

/*
Function that handles collisions
*/
bool handleCollision(Car* const car, bool isPlayer) {
    // Check if the car is not currently exploding and has collided at its front position
    if (!car->isExploding() 
		&& (collisionHandler.CollidesWithBuilding(car, car->GetFront().x, car->GetFront().z) 
			|| (isPlayer && collisionHandler.CollidesWithAI(car, car->GetFront().x, car->GetFront().z))
		))
	{
        car->setExploding(); // Trigger explosion state

        // If it's the player's car, stop the game and mark them as dead
        if (isPlayer) {
            gameRunning = false;
            dead = true;
        }
    }

    // If the car is in an exploding state
    if (car->isExploding()) {
        // If explosion time is less than 1 second (1000 ms), render the explosion
        if (car->TimeElapsed() < 1000) {
            glUseProgram(instancingProgram);              // Use the particle instancing shader
            explode(car->GetPosition(), car);             // Trigger explosion at car's position
            glUseProgram(program);                        // Switch back to main shader
        } else {
            car->stopExploding();                         // End the explosion state

            // If it was the player's car, reset in-game timer
            if (isPlayer)
                inGameTimeSinceStart_ms = static_cast<std::chrono::milliseconds>(0);

            // Reset car's position to the spawn point
            car->SetPosition(120.0, 0.0, 120.0);

            // Reset the explosion timer
            car->SetTimeCounter(0.0);
        }

        // Return true to indicate explosion is active
        return true;
    }

    // No collision or explosion
    return false;
}

/*
Function that draws the cars
*/
void drawCars()
{
    // Set the specular exponent for lighting calculations in the shader
    glUniform1f(glGetUniformLocation(program, "specularExponent"), 60);

    // Render the player car if it's not currently exploding (handleCollision returns false)
    if (!handleCollision(playerCar, true))
        playerCar->Render();

    // Iterate through all AI cars
    for (Car* const car : otherCars) 
        // Render only if the car is not exploding
        if (!handleCollision(car, false))
            car->Render();
}

/*
Function that draws the skybox
*/
void drawSkyBox()
{
    // Disable depth test and face culling to make sure the skybox is always rendered in the background
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    // Copy the current camera matrix and clear translation so the skybox stays stationary relative to camera orientation
    skyMatrix = lookAtMatrix;
    skyMatrix.m[3] = 0;   // X translation
    skyMatrix.m[7] = 0;   // Y translation
    skyMatrix.m[11] = 0;  // Z translation

    // Send the skyMatrix to the shader
    glUniformMatrix4fv(glGetUniformLocation(skyProgram, "skyMatrix"), 1, GL_TRUE, skyMatrix.m);

    // Bind the skybox texture to texture unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, skyTex);

    // Render the skybox model with the sky shader
    DrawModel(skybox, skyProgram, "in_Position", NULL, "inTexCoord");

    // Re-enable depth testing after skybox is drawn
    glEnable(GL_DEPTH_TEST);
}

/*
Function that is run once every frame
*/
void gameUpdate(std::chrono::milliseconds deltaTime) {
    // Add the time elapsed this frame to the total in-game time counter
    inGameTimeSinceStart_ms += deltaTime;

    // Move the player's car forward based on elapsed time
    playerCar->MoveForward(deltaTime);

    // Move each AI car forward based on elapsed time
    for (AICar* const car : otherCars)
        car->MoveForward(deltaTime);
}

/*
Formats a duration in milliseconds into a string with the format HH:MM:SS:MMM.
If compiled with GCC 12 or newer, uses std::format (C++20). Otherwise builds the string manually.
*/
std::string formatTime(int64_t milliseconds) {
    const int milli = milliseconds % 1000;                           // Milliseconds (0–999)
    const int sec = (milliseconds / 1000) % 60;                      // Seconds (0–59)
    const int minutes = (milliseconds / 1000 / 60) % 60;             // Minutes (0–59)
    const int hours = milliseconds / 1000 / 60 / 60;                 // Hours (0+)

#if defined(__GNUC__) && (__GNUC__ >= 12)
    // Uses std::format if available (requires C++20)
    return std::format("{:02d}:{:02d}:{:02d}:{:03d}", hours, minutes, sec, milli);
#else
    // Fallback manual string formatting for compilers without C++20 support
    std::string res; 
    if (hours < 10) res += '0';
    res += std::to_string(hours) + ':';

    if (minutes < 10) res += '0';
    res += std::to_string(minutes) + ':';

    if (sec < 10) res += '0';
    res += std::to_string(sec) + ':';

    if (milli < 100) res += '0';
    if (milli < 10) res += '0';
    res += std::to_string(milli);

    return res;
#endif    
}

/*
Draws the in-game timer using a custom font.
*/
void drawTimer() {
    my_stbtt_set_color(1, 0, 1); // Set text color to magenta (RGB: 1, 0, 1)
    
    // Convert elapsed time to formatted string and print it at coordinates (200, 50)
    my_stbtt_print(200, 50, formatTime(inGameTimeSinceStart_ms.count()).c_str(), timerFont);
}

/*
Displays debugging information such as the player's position and collision count.
*/
void displayDebugInfo() {
    size_t const collisionObjects = collisionHandler.GetCollisionObjectCount(); // Get number of registered collision rectangles

    my_stbtt_set_color(1, 0, 0); // Set debug text color to red

    // Print debug header and labels
    my_stbtt_print(10, 200, "DEBUG", debugFont);
    my_stbtt_print(10, 250, "Player Car:", debugFont);

    // Display player's X position
    float continuationPoint = my_stbtt_print(10, 300, "-x=", debugFont);
    my_stbtt_print(continuationPoint, 300, std::to_string(playerCar->GetPosition().x).c_str(), debugFont);

    // Display player's Y position
    continuationPoint = my_stbtt_print(10, 350, "-y=", debugFont);
    my_stbtt_print(continuationPoint, 350, std::to_string(playerCar->GetPosition().y).c_str(), debugFont);

    // Display player's Z position
    continuationPoint = my_stbtt_print(10, 400, "-z=", debugFont);
    my_stbtt_print(continuationPoint, 400, std::to_string(playerCar->GetPosition().z).c_str(), debugFont);

    // Display player's front vector X component
    continuationPoint = my_stbtt_print(10, 450, "-frontx=", debugFont);
    my_stbtt_print(continuationPoint, 450, std::to_string(playerCar->GetFront().x).c_str(), debugFont);

    // Display player's front vector Y component
    continuationPoint = my_stbtt_print(10, 500, "-fronty=", debugFont);
    my_stbtt_print(continuationPoint, 500, std::to_string(playerCar->GetFront().y).c_str(), debugFont);

    // Display player's front vector Z component
    continuationPoint = my_stbtt_print(10, 550, "-frontz=", debugFont);
    my_stbtt_print(continuationPoint, 550, std::to_string(playerCar->GetFront().z).c_str(), debugFont);

    // Display number of collision objects
    continuationPoint = my_stbtt_print(10, 600, "Collision Objects: ", debugFont);
    my_stbtt_print(continuationPoint, 600, std::to_string(collisionObjects).c_str(), debugFont);

	// Display first collisionObject
	continuationPoint = my_stbtt_print(10, 650, "collisionObjects[0]: ", debugFont);
    continuationPoint = my_stbtt_print(continuationPoint, 650, std::to_string(collisionHandler.GetCollisionObject(0)->GetCenter().x).c_str(), debugFont);
	continuationPoint = my_stbtt_print(continuationPoint, 650, ", ", debugFont);
    continuationPoint = my_stbtt_print(continuationPoint, 650, std::to_string(collisionHandler.GetCollisionObject(0)->GetCenter().y).c_str(), debugFont);
}

// Matrix used for transforming world coordinates into light space for shadow mapping
mat4 matrixMLP;

/*
Renders the scene from the light's point of view into the shadow depth map
*/
void renderShadowDepthMap() {
    // Bind the framebuffer object to render only to the shadow depth texture
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, depthMapFBO);

    // Store current window dimensions so we can restore the viewport afterward
    int widthBefore = glutGet(GLUT_WINDOW_WIDTH);
    int heightBefore = glutGet(GLUT_WINDOW_HEIGHT);

    // Set viewport to match shadow map resolution
    glViewport(0, 0, shadWidth, shadHeight);

    // Clear only the depth buffer (no color rendering)
    glClear(GL_DEPTH_BUFFER_BIT);

    // Define near and far planes for the light's orthographic projection
    float near_plane = 1.0f, far_plane = 400.5f;

    // Create an orthographic projection from the light’s perspective
    mat4 lightProjection = ortho(-30.0f, 290.0f, -30.0f, 120.0f, near_plane, far_plane);

    // Compute view matrix from light position looking at the player car
    matrixMLP = lightProjection * lookAt(
        playerCar->GetPosition() + sunDirection * 120, // Light position (offset from car)
        playerCar->GetPosition(),                      // Look-at target (the car)
        vec3(0, 1, 0)                                  // Up direction
    );

    // Use the shadow shader program
    glUseProgram(shadowProgram);

    // Pass the combined light projection matrix to the shader
    glUniformMatrix4fv(
        glGetUniformLocation(shadowProgram, "mvp"),
        1, GL_TRUE, matrixMLP.m
    );

    // Render all building geometry into the shadow map (without textures)
    map.RenderBuildingsShadow();

    // Render player car into the shadow map
    playerCar->RenderNoTexture();

    // Render all AI cars into the shadow map
    for (Car* const car : otherCars)
        car->RenderNoTexture();

    // Restore framebuffer and viewport to default for regular rendering
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glViewport(0, 0, widthBefore, heightBefore);
}

// Vertex Array Object and Vertex Buffer Object for the quad used to display the shadow map
unsigned int quadVAO = 0;
unsigned int quadVBO;

/*
Displays the contents of the shadow depth map on screen using a fullscreen quad
*/
void displayShadowDepthMap() {
    // Use the shader program designed to visualize the depth map
    glUseProgram(debugDepthMapProgram);

    // Bind the shadow depth texture to texture unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, depthMap);

    // Set shader uniforms for near and far planes (used to linearize depth values)
    glUniform1f(glGetUniformLocation(debugDepthMapProgram, "near_plane"), 1.0f);
    glUniform1f(glGetUniformLocation(debugDepthMapProgram, "far_plane"), 7.5f);

    // If the quad VAO hasn't been initialized yet, set it up now
    if (quadVAO == 0) {
        // Vertex data for a fullscreen quad (x, y, z, u, v)
        float quadVertices[] = {
            // positions        // texture coords
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // Top-left
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,  // Bottom-left
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,  // Top-right
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f   // Bottom-right
        };

        // Generate and bind VAO and VBO
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);

        // Upload quad vertex data to the GPU
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);

        // Position attribute (location 0): 3 floats per vertex
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);

        // Texture coordinate attribute (location 1): 2 floats per vertex, offset by 3 floats
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }

    // Bind the VAO and draw the quad using triangle strip
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0); // Unbind VAO
}

// Keeps track of the time at the start of the previous frame
std::chrono::time_point lastFrameStart = std::chrono::high_resolution_clock::now();

/*
Function called every frame to render the scene
*/
void display(void)
{
	// Calculate time elapsed since the last frame
	const std::chrono::milliseconds timeSinceStartOfLastFrame =
		std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::high_resolution_clock::now() - lastFrameStart);
	lastFrameStart = std::chrono::high_resolution_clock::now();

	// Update game state if the game is running
	if (gameRunning) {
		gameUpdate(timeSinceStartOfLastFrame);
	}

	printError("pre display");

	// Clear the screen (color and depth buffers)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Handle user input
	checkKeys(timeSinceStartOfLastFrame);

	// Render skybox
	glUseProgram(skyProgram);
	drawSkyBox();

	printError("before shadow render");

	// Render scene from light's perspective to generate shadow depth map 
	renderShadowDepthMap();

	printError("after shadow render");

	// Set up main shader for rendering the world 
	glUseProgram(program);

	// Bind the main texture to texture unit 0
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, myTex);

	// Bind the shadow map texture to texture unit 1
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, depthMap);

	// Ensure shadow texture sampling uses the correct texture unit (GL_TEXTURE0)
	glActiveTexture(GL_TEXTURE0);
	glUniform1i(glGetUniformLocation(program, "shadow"), 1);

	// Compute shadow transformation matrix
	float const shadowBias{0.0005f};
	mat4 matrixShadow = T(0.5, 0.5, 0.5 - shadowBias) * S(0.5, 0.5, 0.5) * matrixMLP;

	// Pass uniforms to the shader
	glUniformMatrix4fv(glGetUniformLocation(program, "matrixShadow"), 1, GL_TRUE, matrixShadow.m);
	glUniform3fv(glGetUniformLocation(program, "sunDirection"), 1, &sunDirection.x);
	glUniform3fv(glGetUniformLocation(program, "sunColor"), 1, &sunColor.x);
	glUniformMatrix4fv(glGetUniformLocation(program, "projMatrix"), 1, GL_TRUE, projectionMatrix);
	glUniformMatrix4fv(glGetUniformLocation(program, "lookAtMatrix"), 1, GL_TRUE, lookAtMatrix.m);

	// Render world objects
	drawEnvironment();  // Terrain, roads, and buildings
	drawCars();         // Player and AI cars
	drawTimer();        // Display game timer

	// If player is dead and not paused, show the start screen
	if (!gameRunning && !playerCar->isExploding() && !paused && dead) {
		onStart = true;
		drawStartScreen();
	} else {
		onStart = false;
	}

	printError("display");

	// Display debug information if debug mode is enabled
	if (debugMode) {
		displayDebugInfo();
	}

	// Show the shadow depth map visualization if debug mode is active
	if (debugShadowMap) {
		displayShadowDepthMap();
	}

	// Swap buffers to display the rendered frame
	glutSwapBuffers();
}

/*
Main entry point of the program.
Initializes OpenGL context, sets up the window and rendering, and starts the main loop.
*/
int main(int argc, char *argv[])
{
	// Initialize GLUT with RGB color mode, double buffering, and depth buffer
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

	// Pass command-line arguments to GLUT
	glutInit(&argc, argv);

	// Set OpenGL context version to 3.2
	glutInitContextVersion(3, 2);

	// Set initial window size (width x height)
	glutInitWindowSize(600, 600);

	// Create a window with the title "Project"
	glutCreateWindow("Project");

	// Set a repeating timer to call the display function every 20 milliseconds
	glutRepeatingTimer(20);

	// Register the display callback function to render each frame
	glutDisplayFunc(display);

	// Perform initial setup (loading models, shaders, textures, etc.)
	init();

	// Start the main loop — this keeps the application running and responsive
	glutMainLoop();

	// This line is never reached, but included for completeness
	return 0;
}

