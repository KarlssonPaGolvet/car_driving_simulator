#pragma once  // Ensure the header is only included once during compilation

#include "GL_utilities.h"      // OpenGL utility functions
#include "MicroGlut.h"         // GLUT wrapper
#include "LittleOBJLoader.h"   // For loading 3D models in OBJ format

// Represents a GLSL shader program with references to uniform/attribute variable names
struct Shader {
    GLuint program;                          // OpenGL program ID
    const char* vertexVariableName;          // Name of vertex attribute in the shader
    const char* normalVariableName;          // Name of normal attribute
    const char* texCoordVariableName;        // Name of texture coordinate attribute
    const char* mtvMatrixVariableName;       // Name of the model-to-view matrix uniform
    const char* colorVariableName;           // Name of color uniform
    const char* textureToggleVariableName;   // Name of uniform controlling whether texture is used
} typedef Shader;

// Represents a texture bound to a specific texture unit
struct Texture {
    GLuint texUnit;     // Texture unit to activate
    GLuint texture;     // OpenGL texture object ID
} typedef Texture;

// RenderObject handles drawing a model with a shader
class RenderObject {
    Model* model;         // Pointer to the 3D model
    mat4 mtvMatrix;       // Model-to-view matrix
    Shader shader;        // Shader used for normal rendering
    Shader shadowShader;  // Shader used for shadow rendering
    vec3 color;           // Base color
    bool hasTexture;      // Indicates whether the object uses a texture
    Texture texture;      // Texture information

public:
    [[deprecated("Only use this if you will use another constructor before object use")]]
    RenderObject() {}

    // Constructor for untextured objects
    RenderObject(Model* const model, mat4 const mtvMatrix, Shader const shader, Shader const shadowShader, vec3 const color)
        : model{model}, mtvMatrix{mtvMatrix}, shader{shader}, shadowShader{shadowShader}, color{color}, hasTexture{false} {}

    // Constructor for textured objects
    RenderObject(Model* const model, mat4 const mtvMatrix, Shader const shader, Shader const shadowShader, Texture const texture)
        : model{model}, mtvMatrix{mtvMatrix}, shader{shader}, shadowShader{shadowShader}, hasTexture{true}, texture{texture} {}

    // Updates the transformation matrix (e.g., for moving or rotating the object)
    void updateMTVMatrix(mat4 const mtvMatrix) {
        this->mtvMatrix = mtvMatrix;
    }

    // Renders the object:
    // - If textured, binds the texture and toggles the shader accordingly
    // - If untextured, sends the solid color to the shader
    void Render() const {
        if (hasTexture) {
            glUniform1f(glGetUniformLocation(shader.program, shader.textureToggleVariableName), 1);
            glActiveTexture(texture.texUnit);
            glBindTexture(GL_TEXTURE_2D, texture.texture);
        } else {
            glUniform1f(glGetUniformLocation(shader.program, shader.textureToggleVariableName), 0);
            glUniform3fv(glGetUniformLocation(shader.program, shader.colorVariableName), 1, (GLfloat*)&color);
        }

        glUniformMatrix4fv(glGetUniformLocation(shader.program, shader.mtvMatrixVariableName), 1, GL_TRUE, mtvMatrix.m);
        DrawModel(model, shader.program, shader.vertexVariableName, shader.normalVariableName, shader.texCoordVariableName);
    }

    // Renders the object using the shadow shader
    void RenderNoTexture() const {
        glUniformMatrix4fv(glGetUniformLocation(shadowShader.program, shadowShader.mtvMatrixVariableName), 1, GL_TRUE, mtvMatrix.m);
        DrawModel(model, shadowShader.program, shadowShader.vertexVariableName, NULL, NULL);
    }
};
