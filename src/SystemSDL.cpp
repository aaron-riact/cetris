/* 
 * File:   SystemGL.cpp
 * Author: cecco
 * 
 * Created on 23 marzo 2015, 22.14
 * Updated for Modern OpenGL with shaders
 */


#include <stdio.h>
#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <GL/glew.h>
#include <SDL2/SDL_opengl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "SystemSDL.h"
#include "Renderer.h"
#include "utils.h"


SystemSDL::SystemSDL(int width, int height, int bpp) {

    this->height = height;
    this->width = width;
    this->bpp = bpp;
}


SystemSDL::~SystemSDL() {

    Renderer::getInstance().cleanup();
    Mix_Quit();
    TTF_Quit();
    SDL_Quit();
}

bool SystemSDL::init() {

    // Initialize SDL
    if( SDL_Init( SDL_INIT_EVERYTHING ) < 0 ) {
        printf( "SDL could not initialize! SDL Error: %s\n", Mix_GetError() );
        return false;
    }

    // Request OpenGL 3.3 Core Profile
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // Load icon
    SDL_Surface *icon = SDL_LoadBMP(data("data/icon.bmp").c_str());
    if(icon == NULL) {
         printf("Icon load error: %s\n", SDL_GetError());
    } else {
        SDL_SetColorKey(icon, SDL_TRUE, 
                SDL_MapRGB(icon->format, 255, 0, 255));
    } 
    
    // Create window with OpenGL context
    screen = SDL_CreateWindow("Cetris", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 
                              width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (screen == nullptr) {
        printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
        return false;
    }

    SDL_SetWindowIcon(screen, icon);

    // Create OpenGL context
    SDL_GLContext glcontext = SDL_GL_CreateContext(screen);
    if (glcontext == nullptr) {
        printf("OpenGL context could not be created! SDL Error: %s\n", SDL_GetError());
        return false;
    }

    // Initialize the renderer (which initializes GLEW and shaders)
    Renderer::getInstance().init("shaders");

    // Setup projection matrix
    float aspect = (float)width / (float)height;
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 1000.0f);
    Renderer::getInstance().setProjection(projection);

    // Setup view matrix (identity for now, camera at origin looking at -Z)
    glm::mat4 view = glm::mat4(1.0f);
    Renderer::getInstance().setView(view);

    // Setup lighting
    Renderer::getInstance().setLightPos(glm::vec3(0.0f, 0.0f, 0.0f));
    Renderer::getInstance().setLightColor(glm::vec3(0.8f, 0.8f, 0.8f));
    Renderer::getInstance().setAmbientColor(glm::vec3(0.2f, 0.2f, 0.2f));

    glClearColor(0, 0, 0, 0);
    glViewport(0, 0, width, height);

    // Check for error
    GLenum error = glGetError();
    if( error != GL_NO_ERROR ) {
        printf("Error initializing OpenGL!\n");
        return false;
    }
    
    // Initialize SDL_ttf
    if( TTF_Init() == -1 ) {
        printf( "SDL_ttf could not initialize! SDL_ttf Error: %s\n", Mix_GetError() );
        return false;
    }

    // Initialize SDL_mixer
    if( Mix_OpenAudio( 44100, AUDIO_S16SYS, 6, 2048 ) < 0 ) {
        printf( "SDL_mixer could not initialize! SDL_mixer Error: %s\n", Mix_GetError() );
        return false;
    }

    Game = new SysGame();

    if(!Game->load())
        return false;

    return true;
}


void SystemSDL::loop() {

    quitLoop = false;
    Uint32 timer;
    dt = 0;   
    
    while(!quitLoop) {
        timer = SDL_GetTicks();

        eventUpdate();

        Game->update(dt);

        // Clear color buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Reset model matrix for new frame
        Renderer::getInstance().loadIdentity();

        Game->render();

        // Update screen
        SDL_GL_SwapWindow(screen);
        
        timer = SDL_GetTicks() - timer;
        dt = (float)(timer) / 1000;
    }
}

void SystemSDL::eventUpdate() {
    // While there are events to handle
    while( SDL_PollEvent( &event ) ) {

        if( event.type == SDL_QUIT ) {
            quitLoop = true;
        } else if( event.type == SDL_KEYDOWN ) {
            Game->keypressed(event);
        } else if(event.type == SDL_KEYUP) {
            Game->keyrelased(event);
        }

        if(event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED) {
            std::cout << "Get resize\n";
            width = event.window.data1;
            height = event.window.data2;
            glViewport(0, 0, width, height);

            // Update projection matrix
            float aspect = (float)width / (float)height;
            glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 1000.0f);
            Renderer::getInstance().setProjection(projection);
        }
    }
    
    if(Game->toQuit())
        quitLoop = true;
}

