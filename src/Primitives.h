/* 
 * File:   Primitives.h
 * Author: cecco
 *
 * Created on 24 marzo 2015, 17.31
 * Updated for Modern OpenGL with shaders
 */
#include <iostream>
#include <SDL2/SDL.h>
#include <GL/glew.h>
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_ttf.h>

#ifndef PRIMITIVES_H
#define	PRIMITIVES_H

struct COLOR {
    float r, g, b, a;
};
    
void drawCube(float l);
void drawColoredCube(float l, COLOR col);
void drawColoredCharCube(float l, COLOR col, SDL_Color charcol, const char* text, TTF_Font *font);
void drawCharQuad(float l, SDL_Color charcol, const char* text, TTF_Font *font);
void drawText(float h, float w, SDL_Color charcol, const char* text, TTF_Font *font, float alpha);

// Utility function to create texture from text
GLuint createTextTexture(const char* text, TTF_Font* font, SDL_Color color);

#endif	/* PRIMITIVES_H */

