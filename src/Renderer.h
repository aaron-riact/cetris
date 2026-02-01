/*
 * File:   Renderer.h
 * Modern OpenGL Renderer with VAO/VBO
 */

#ifndef RENDERER_H
#define RENDERER_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stack>
#include <vector>
#include "Shader.h"

// Cube vertex data with positions and normals
static const float cubeVertices[] = {
    // positions          // normals
    // Top face (y = 1)
     1.0f,  1.0f, -1.0f,   0.0f,  1.0f,  0.0f,
    -1.0f,  1.0f, -1.0f,   0.0f,  1.0f,  0.0f,
    -1.0f,  1.0f,  1.0f,   0.0f,  1.0f,  0.0f,
     1.0f,  1.0f,  1.0f,   0.0f,  1.0f,  0.0f,
    
    // Bottom face (y = -1)
     1.0f, -1.0f,  1.0f,   0.0f, -1.0f,  0.0f,
    -1.0f, -1.0f,  1.0f,   0.0f, -1.0f,  0.0f,
    -1.0f, -1.0f, -1.0f,   0.0f, -1.0f,  0.0f,
     1.0f, -1.0f, -1.0f,   0.0f, -1.0f,  0.0f,
    
    // Front face (z = 1)
     1.0f,  1.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,   0.0f,  0.0f,  1.0f,
     1.0f, -1.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    
    // Back face (z = -1)
     1.0f, -1.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,   0.0f,  0.0f, -1.0f,
     1.0f,  1.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    
    // Left face (x = -1)
    -1.0f,  1.0f,  1.0f,  -1.0f,  0.0f,  0.0f,
    -1.0f,  1.0f, -1.0f,  -1.0f,  0.0f,  0.0f,
    -1.0f, -1.0f, -1.0f,  -1.0f,  0.0f,  0.0f,
    -1.0f, -1.0f,  1.0f,  -1.0f,  0.0f,  0.0f,
    
    // Right face (x = 1)
     1.0f,  1.0f, -1.0f,   1.0f,  0.0f,  0.0f,
     1.0f,  1.0f,  1.0f,   1.0f,  0.0f,  0.0f,
     1.0f, -1.0f,  1.0f,   1.0f,  0.0f,  0.0f,
     1.0f, -1.0f, -1.0f,   1.0f,  0.0f,  0.0f,
};

static const unsigned int cubeIndices[] = {
    0, 1, 2,  2, 3, 0,     // Top
    4, 5, 6,  6, 7, 4,     // Bottom
    8, 9, 10, 10, 11, 8,   // Front
    12, 13, 14, 14, 15, 12, // Back
    16, 17, 18, 18, 19, 16, // Left
    20, 21, 22, 22, 23, 20  // Right
};

// Wireframe cube (edges only)
static const float cubeLineVertices[] = {
    // 8 vertices of a unit cube
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
};

static const unsigned int cubeLineIndices[] = {
    // Bottom
    0, 1, 1, 2, 2, 3, 3, 0,
    // Top
    4, 5, 5, 6, 6, 7, 7, 4,
    // Sides
    0, 4, 1, 5, 2, 6, 3, 7
};

// Quad for text rendering
static const float quadVertices[] = {
    // positions        // texture coords
    -1.0f, -1.0f, 0.0f,  0.0f, 1.0f,
     1.0f, -1.0f, 0.0f,  1.0f, 1.0f,
     1.0f,  1.0f, 0.0f,  1.0f, 0.0f,
    -1.0f,  1.0f, 0.0f,  0.0f, 0.0f,
};

static const unsigned int quadIndices[] = {
    0, 1, 2, 2, 3, 0
};

class Renderer {
public:
    static Renderer& getInstance() {
        static Renderer instance;
        return instance;
    }

    void init(const std::string& shaderPath);
    void cleanup();

    // Matrix stack operations (to replace glPushMatrix/glPopMatrix)
    void pushMatrix();
    void popMatrix();
    void loadIdentity();
    
    // Transformations (to replace glTranslatef, glRotatef, glScalef)
    void translate(float x, float y, float z);
    void rotate(float angle, float x, float y, float z);
    void scale(float x, float y, float z);
    
    // Set projection and view matrices
    void setProjection(const glm::mat4& proj);
    void setView(const glm::mat4& view);
    glm::mat4 getProjection() const { return projection; }
    glm::mat4 getView() const { return viewMatrix; }
    glm::mat4 getModelMatrix() const { return matrixStack.empty() ? glm::mat4(1.0f) : matrixStack.top(); }
    
    // Lighting
    void setLightPos(const glm::vec3& pos) { lightPos = pos; }
    void setLightColor(const glm::vec3& color) { lightColor = color; }
    void setAmbientColor(const glm::vec3& color) { ambientColor = color; }
    
    // Drawing functions
    void drawCube(float l);
    void drawColoredCube(float l, float r, float g, float b, float a);
    void drawWireframeCube(float l, float r, float g, float b, float a);
    void drawTextQuad(float l, GLuint textureID, float r, float g, float b, float a);
    void drawText(float h, float w, GLuint textureID, float r, float g, float b, float alpha);
    
    // Gradient quad drawing (for background effects)
    void drawGradientQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                          float r1, float g1, float b1, float a1,
                          float r2, float g2, float b2, float a2,
                          float r3, float g3, float b3, float a3,
                          float r4, float g4, float b4, float a4);

    Shader& getCubeShader() { return cubeShader; }
    Shader& getLineShader() { return lineShader; }
    Shader& getTextShader() { return textShader; }
    Shader& getGradientShader() { return gradientShader; }

private:
    Renderer() = default;
    ~Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    // Shaders
    Shader cubeShader;
    Shader lineShader;
    Shader textShader;
    Shader gradientShader;

    // VAOs and VBOs
    GLuint cubeVAO, cubeVBO, cubeEBO;
    GLuint lineVAO, lineVBO, lineEBO;
    GLuint quadVAO, quadVBO, quadEBO;
    GLuint gradientVAO, gradientVBO, gradientEBO;

    // Matrices
    std::stack<glm::mat4> matrixStack;
    glm::mat4 projection;
    glm::mat4 viewMatrix;

    // Lighting
    glm::vec3 lightPos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 lightColor = glm::vec3(0.8f, 0.8f, 0.8f);
    glm::vec3 ambientColor = glm::vec3(0.2f, 0.2f, 0.2f);

    void setupCubeBuffers();
    void setupLineBuffers();
    void setupQuadBuffers();
    void setupGradientBuffers();
};

#endif
