#pragma once
#include "GL_utilities.h"
#include "MicroGlut.h"
#include "LittleOBJLoader.h"

struct Shader{
    GLuint program;
    const char* vertexVariableName;
    const char* normalVariableName; 
    const char* texCoordVariableName;
    const char* mtvMatrixVariableName;
    const char* colorVariableName;
    const char* textureToggleVariableName;
} typedef Shader;

struct Texture{
    GLuint texUnit;
    GLuint texture;
} typedef Texture;

class RenderObject {
    Model* model;
    mat4 mtvMatrix;
    Shader shader;
    Shader shadowShader;
    vec3 color;
    bool hasTexture;
    Texture texture;

public:
    [[deprecated("Only use this if you will use another constructor before object use")]]
    RenderObject() {}

    RenderObject(Model* const model, mat4 const mtvMatrix, Shader const shader, Shader const shadowShader, vec3 const color)
        : model{model}, mtvMatrix{mtvMatrix}, shader{shader}, shadowShader{shadowShader}, color{color}, hasTexture{false} {};

    RenderObject(Model* const model, mat4 const mtvMatrix, Shader const shader, Shader const shadowShader, Texture const texture)
    : model{model}, mtvMatrix{mtvMatrix}, shader{shader}, shadowShader{shadowShader}, hasTexture{true}, texture{texture} {};

    void updateMTVMatrix(mat4 const mtvMatrix){
        this->mtvMatrix = mtvMatrix;
    }

    void Render() const {
        if (hasTexture){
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

    void RenderNoTexture() const {
        glUniformMatrix4fv(glGetUniformLocation(shadowShader.program, shadowShader.mtvMatrixVariableName), 1, GL_TRUE, mtvMatrix.m);
        DrawModel(model, shadowShader.program, shadowShader.vertexVariableName, NULL, NULL);
    }


};