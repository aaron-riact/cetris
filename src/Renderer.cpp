/*
 * File:   Renderer.cpp
 * Modern OpenGL Renderer Implementation
 */

#include "Renderer.h"
#include <iostream>

void Renderer::init(const std::string& shaderPath) {
    // Initialize GLEW
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error: GLEW initialization failed: " << glewGetErrorString(err) << std::endl;
        return;
    }

    // Clear any errors from GLEW init
    glGetError();

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    // Load shaders
    cubeShader = Shader((shaderPath + "/cube.vert").c_str(), 
                        (shaderPath + "/cube.frag").c_str());
    lineShader = Shader((shaderPath + "/line.vert").c_str(), 
                        (shaderPath + "/line.frag").c_str());
    textShader = Shader((shaderPath + "/text.vert").c_str(), 
                        (shaderPath + "/text.frag").c_str());
    gradientShader = Shader((shaderPath + "/gradient.vert").c_str(), 
                            (shaderPath + "/gradient.frag").c_str());

    // Setup buffers
    setupCubeBuffers();
    setupLineBuffers();
    setupQuadBuffers();
    setupGradientBuffers();

    // Initialize matrix stack with identity
    matrixStack.push(glm::mat4(1.0f));
    projection = glm::mat4(1.0f);
    viewMatrix = glm::mat4(1.0f);

    // Enable depth testing and blending
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::cleanup() {
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeEBO);

    glDeleteVertexArrays(1, &lineVAO);
    glDeleteBuffers(1, &lineVBO);
    glDeleteBuffers(1, &lineEBO);

    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteBuffers(1, &quadEBO);

    glDeleteVertexArrays(1, &gradientVAO);
    glDeleteBuffers(1, &gradientVBO);
    glDeleteBuffers(1, &gradientEBO);
}

void Renderer::setupCubeBuffers() {
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);

    glBindVertexArray(cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Renderer::setupLineBuffers() {
    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);
    glGenBuffers(1, &lineEBO);

    glBindVertexArray(lineVAO);

    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeLineVertices), cubeLineVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lineEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeLineIndices), cubeLineIndices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void Renderer::setupQuadBuffers() {
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glGenBuffers(1, &quadEBO);

    glBindVertexArray(quadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Renderer::pushMatrix() {
    matrixStack.push(matrixStack.top());
}

void Renderer::popMatrix() {
    if (matrixStack.size() > 1) {
        matrixStack.pop();
    }
}

void Renderer::loadIdentity() {
    if (!matrixStack.empty()) {
        matrixStack.top() = glm::mat4(1.0f);
    }
}

void Renderer::translate(float x, float y, float z) {
    if (!matrixStack.empty()) {
        matrixStack.top() = glm::translate(matrixStack.top(), glm::vec3(x, y, z));
    }
}

void Renderer::rotate(float angle, float x, float y, float z) {
    if (!matrixStack.empty()) {
        matrixStack.top() = glm::rotate(matrixStack.top(), glm::radians(angle), glm::vec3(x, y, z));
    }
}

void Renderer::scale(float x, float y, float z) {
    if (!matrixStack.empty()) {
        matrixStack.top() = glm::scale(matrixStack.top(), glm::vec3(x, y, z));
    }
}

void Renderer::setProjection(const glm::mat4& proj) {
    projection = proj;
}

void Renderer::setView(const glm::mat4& view) {
    viewMatrix = view;
}

void Renderer::drawCube(float l) {
    drawColoredCube(l, 1.0f, 1.0f, 1.0f, 1.0f);
}

void Renderer::drawColoredCube(float l, float r, float g, float b, float a) {
    cubeShader.use();

    glm::mat4 model = matrixStack.top();
    model = glm::scale(model, glm::vec3(l, l, l));

    cubeShader.setMat4("model", model);
    cubeShader.setMat4("view", viewMatrix);
    cubeShader.setMat4("projection", projection);
    cubeShader.setVec4("objectColor", glm::vec4(r, g, b, a));
    cubeShader.setVec3("lightPos", lightPos);
    cubeShader.setVec3("lightColor", lightColor);
    cubeShader.setVec3("ambientColor", ambientColor);
    cubeShader.setFloat("alpha", 1.0f);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glBindVertexArray(cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    // Draw wireframe outline
    drawWireframeCube(l, 0.0f, 0.0f, 0.0f, 1.0f);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::drawWireframeCube(float l, float r, float g, float b, float a) {
    lineShader.use();

    glm::mat4 model = matrixStack.top();
    model = glm::scale(model, glm::vec3(l, l, l));

    lineShader.setMat4("model", model);
    lineShader.setMat4("view", viewMatrix);
    lineShader.setMat4("projection", projection);
    lineShader.setVec4("lineColor", glm::vec4(r, g, b, a));

    glLineWidth(2.5f);
    glBindVertexArray(lineVAO);
    glDrawElements(GL_LINES, 24, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer::drawTextQuad(float l, GLuint textureID, float r, float g, float b, float a) {
    textShader.use();

    glm::mat4 model = matrixStack.top();
    model = glm::scale(model, glm::vec3(l, l, 1.0f));

    textShader.setMat4("model", model);
    textShader.setMat4("view", viewMatrix);
    textShader.setMat4("projection", projection);
    textShader.setVec4("textColor", glm::vec4(r, g, b, 1.0f));
    textShader.setFloat("alpha", a);
    textShader.setInt("textTexture", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glBindVertexArray(quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer::drawText(float h, float w, GLuint textureID, float r, float g, float b, float alpha) {
    textShader.use();

    glm::mat4 model = matrixStack.top();

    textShader.setMat4("model", model);
    textShader.setMat4("view", viewMatrix);
    textShader.setMat4("projection", projection);
    textShader.setVec4("textColor", glm::vec4(r, g, b, 1.0f));
    textShader.setFloat("alpha", alpha);
    textShader.setInt("textTexture", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Create dynamic quad for text with specific dimensions (two triangles)
    float textQuadVerts[] = {
        // First triangle
        0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        w,    0.0f, 0.0f,  1.0f, 1.0f,
        w,    h,    0.0f,  1.0f, 0.0f,
        // Second triangle
        w,    h,    0.0f,  1.0f, 0.0f,
        0.0f, h,    0.0f,  0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,  0.0f, 1.0f,
    };

    GLuint tempVAO, tempVBO;
    glGenVertexArrays(1, &tempVAO);
    glGenBuffers(1, &tempVBO);

    glBindVertexArray(tempVAO);
    glBindBuffer(GL_ARRAY_BUFFER, tempVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(textQuadVerts), textQuadVerts, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
    glDeleteBuffers(1, &tempVBO);
    glDeleteVertexArrays(1, &tempVAO);
}

void Renderer::setupGradientBuffers() {
    glGenVertexArrays(1, &gradientVAO);
    glGenBuffers(1, &gradientVBO);
    glGenBuffers(1, &gradientEBO);

    glBindVertexArray(gradientVAO);

    // We'll use dynamic vertex data, so just set up the VAO structure
    glBindBuffer(GL_ARRAY_BUFFER, gradientVBO);
    
    // Position attribute (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Color attribute (4 floats)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gradientEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glBindVertexArray(0);
}

void Renderer::drawGradientQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                float r1, float g1, float b1, float a1,
                                float r2, float g2, float b2, float a2,
                                float r3, float g3, float b3, float a3,
                                float r4, float g4, float b4, float a4) {
    gradientShader.use();

    glm::mat4 model = matrixStack.top();
    
    gradientShader.setMat4("model", model);
    gradientShader.setMat4("view", viewMatrix);
    gradientShader.setMat4("projection", projection);

    // Build vertex data: position (x, y, z) + color (r, g, b, a) per vertex
    float vertices[] = {
        x1, y1, 0.0f,  r1, g1, b1, a1,
        x2, y2, 0.0f,  r2, g2, b2, a2,
        x3, y3, 0.0f,  r3, g3, b3, a3,
        x4, y4, 0.0f,  r4, g4, b4, a4,
    };

    glBindVertexArray(gradientVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gradientVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
