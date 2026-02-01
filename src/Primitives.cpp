/* 
 * File:   Primitives.cpp
 * Author: cecco
 * 
 * Created on 24 marzo 2015, 17.31
 * Updated for Modern OpenGL with shaders
 */
#include <SDL2/SDL_ttf.h>

#include "Primitives.h"
#include "Renderer.h"


GLuint createTextTexture(const char* text, TTF_Font* font, SDL_Color color) {
    if (font == NULL || text == NULL) {
        return 0;
    }

    SDL_Surface* sFont = TTF_RenderText_Blended(font, text, color);
    if (sFont == NULL) {
        return 0;
    }

    SDL_Surface* converted = SDL_ConvertSurfaceFormat(sFont, SDL_PIXELFORMAT_RGBA32, 0);
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, converted->w, converted->h, 0, 
                 GL_RGBA, GL_UNSIGNED_BYTE, converted->pixels);

    SDL_FreeSurface(sFont);
    SDL_FreeSurface(converted);

    return textureID;
}


void drawColoredCube(float l, COLOR col) {
    Renderer& renderer = Renderer::getInstance();
    renderer.drawColoredCube(l, col.r, col.g, col.b, col.a);
}

void drawCharQuad(float l, SDL_Color charcol, const char* text, TTF_Font *font) {
    if (font == NULL) {
        printf("Primitive draw error: font not set\n");
        return;
    }

    Renderer& renderer = Renderer::getInstance();
    
    GLuint textureID = createTextTexture(text, font, charcol);
    if (textureID == 0) {
        return;
    }

    // Draw the textured quad
    renderer.drawTextQuad(l, textureID, 
                          charcol.r / 255.0f, charcol.g / 255.0f, charcol.b / 255.0f, 1.0f);

    glDeleteTextures(1, &textureID);
}


void drawColoredCharCube(float l, COLOR col, SDL_Color charcol, const char* text, TTF_Font *font) {
    drawColoredCube(l, col);

    if (font == NULL) {
        printf("Primitive draw error: font not set\n");
        return;
    }
    
    // Move slightly forward to render text on front face
    Renderer& renderer = Renderer::getInstance();
    renderer.pushMatrix();
    renderer.translate(0, 0, l + 0.01f);
    drawCharQuad(l, charcol, text, font);
    renderer.popMatrix();
}


void drawCube(float l) {
    Renderer& renderer = Renderer::getInstance();
    renderer.drawCube(l);
}


void drawText(float h, float w, SDL_Color charcol, const char* text, TTF_Font *font, float alpha) {
    if (font == NULL) {
        printf("Primitive draw error: font not set\n");
        return;
    }

    Renderer& renderer = Renderer::getInstance();

    // Create texture from text
    SDL_Surface* sFont = TTF_RenderText_Blended(font, text, charcol);
    if (sFont == NULL) {
        return;
    }

    SDL_Surface* converted = SDL_ConvertSurfaceFormat(sFont, SDL_PIXELFORMAT_RGBA32, 0);
    
    // Adjust width based on text aspect ratio
    float adjustedW = (float(sFont->w) / float(sFont->h)) * w;

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, converted->w, converted->h, 0, 
                 GL_RGBA, GL_UNSIGNED_BYTE, converted->pixels);

    SDL_FreeSurface(sFont);
    SDL_FreeSurface(converted);

    // Draw using the renderer
    renderer.drawText(h, adjustedW, textureID, 
                      charcol.r / 255.0f, charcol.g / 255.0f, charcol.b / 255.0f, alpha);

    glDeleteTextures(1, &textureID);
}

