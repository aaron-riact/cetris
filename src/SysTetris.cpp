/* 
 * File:   Tetris.cpp
 * Author: cecco
 * 
 * Created on 24 marzo 2015, 17.36
 * Updated for Modern OpenGL with shaders
 */

#include <stdlib.h>
#include <cmath>

#include "SysGame.h"
#include "SysTetris.h"
#include "Renderer.h"


SysTetris::SysTetris(TTF_Font *Font) {

    //init field
    for(int i=0; i<FIELD_H; i++) {
        toRemove[i] = false;
        for(int j=0; j<FIELD_W; j++)
            field[i][j] = NULL;
    }
    
    srand(time(0));
    
    drawScore = new ScoreDraw(Font,l);
    
    currentBrick = newBrick();
    nextBrick = newBrick();
    
    backColor = colorFromId(currentBrick->getID());
}


SysTetris::~SysTetris() {
    if(currentBrick != NULL) {
        currentBrick->delete3dCubes();
        delete currentBrick;
    }    
        
    if(nextBrick != NULL) {
        nextBrick->delete3dCubes();
        delete nextBrick;
    }
    
    for(int i=0; i<FIELD_H; i++)
        for(int j=0; j<FIELD_W; j++)
            if(field[i][j] != NULL) delete field[i][j];
        
    for(Eliminated3dCube* elem : freeBrick3dCube)
        delete elem;
    
    freeBrick3dCube.clear();
    
    delete drawScore;
}

Brick3dCube* SysTetris::getField(int r, int c) {
    return field[r][c];
}

void SysTetris::update(float dt) {
        
    float speed = FallSpeed+AdditionFallSpeed+ score/500;
    speed >= MaxFallSpeed? speed = MaxFallSpeed : speed; 
    
    static bool retToRot= false;
    if(pause) {
        speed=0;
        
        //parte rotazioe della pausa
        if(!gameOver)
            YFieldRot += 600*dt;
        
        //quando riparte deve tornare alla rotazione iniziale
        retToRot= true;
    } else if(retToRot) {
        //torna alla rotazione iniziale
        YFieldRot = fmod(YFieldRot,360);
        lastYFieldRot = fmod(lastYFieldRot,360);
        
        YFieldRot < lastYFieldRot ? YFieldRot += 800*dt :  YFieldRot -= 800*dt;
        
        if(YFieldRot > lastYFieldRot -dt*800*2 && YFieldRot < lastYFieldRot +dt*800*2) {
            YFieldRot = lastYFieldRot;
            retToRot=false;
        }
    }
    
        
    FallTime += speed*dt;
    
    MinTimeMove >0 ? MinTimeMove -= MoveSpeed*dt : MinTimeMove;
    
    int xtmp = currentBrick->getX();
    int ytmp = currentBrick->getY();


    if(FallTime >=10) {        
        if(currentBrick->checkPos( xtmp, ytmp+1,field)) {
            //brick can go down
            currentBrick->setBodyCubesSpeed(Brick::VERTICAL);
            currentBrick->setX(xtmp);
            currentBrick->setY(ytmp+1);
        } else {
            //brick on field
            currentBrick->setBodyCubesSpeed(Brick::ROWFALL);
            score += 10;
            currentBrick->saveOnField(field);
            checkFullLines();
            
            createBrick();
        }    
        FallTime=0;
    }
    
    if(MinTimeMove<= 0) {
        if( Left && currentBrick->checkPos( xtmp-1, ytmp,field)) {
                currentBrick->setBodyCubesSpeed(Brick::LATERAL);
                currentBrick->setX(xtmp-1);
                currentBrick->setY(ytmp);
        } else if (Right && currentBrick->checkPos( xtmp+1, ytmp,field)) {
                currentBrick->setBodyCubesSpeed(Brick::LATERAL);
                currentBrick->setX(xtmp+1);
                currentBrick->setY(ytmp);
        }
        MinTimeMove=10;
    }


    nextBrickRotation += 40*dt;
           
    //update cube cordinates and position
    for(int i=0 ; i<FIELD_H ; i++) {
        for(int j=0; j<FIELD_W; j++) {
            if(field[i][j] != NULL) {
                field[i][j]->setXY(j,i);
                field[i][j]->updatePosition(dt);
            }
        }
    }
    
    //update eliminated cube position
    for( std::list<Eliminated3dCube*>::iterator elem = freeBrick3dCube.begin() ;
         elem != freeBrick3dCube.end() ; elem++) {
        
        if(!(*elem)->updatePosition(dt)) {
            delete (*elem);
            elem =freeBrick3dCube.erase(elem);
        }
    }
    
    currentBrick->update(dt); 
    updateBackColor(dt);
    
    drawScore->update(score, dt);

}

void SysTetris::draw() {
    Renderer& renderer = Renderer::getInstance();
   
    
    //position of the field
    renderer.translate(XField, YField, ZField);
    
    renderer.pushMatrix();
    drawScore->draw();
    renderer.popMatrix();
    
    renderer.rotate(XFieldRot, 1.0f, 0, 0);
    renderer.rotate(YFieldRot, 0, 1.0f, 0);
    renderer.rotate(ZFieldRot, 0, 0, 1.0f);
       
    //move in the top left edge of the field
    renderer.translate(-(l*FIELD_W-1), l*FIELD_H, 0);
       
    renderer.pushMatrix();
    
    int x = currentBrick->getX();
    int y = currentBrick->getY();
    
    //draw current brick
    if(currentBrick->toDraw()) {
        for(int i=0; i<4; i++) {
            Brick3dCube* elem = currentBrick->get3Dcubes()[i];

            renderer.popMatrix();
            renderer.pushMatrix();

            renderer.translate(2*l*elem->getXreal(), -2*l*elem->getYreal(), 0);
            drawColoredCube(l, colorFromId(elem->getID()));
        }
    }
    renderer.popMatrix();
    
    
    //draw cubes on field
    for(int i=0; i<FIELD_H; i++) 
        for(int j=0; j<FIELD_W; j++) { 
            Brick3dCube* tmp = field[i][j];
            
            if( tmp != NULL) {
                renderer.pushMatrix();
                renderer.translate(2*l*tmp->getXreal(), -2*l*tmp->getYreal(), 0.0f);
                drawColoredCube(l, colorFromId(field[i][j]->getID()));
                renderer.popMatrix();
            }
        }
    
    renderer.pushMatrix();
    
    //draw  next brick
    renderer.translate(2*l*(FIELD_W-2), -l*4, +10); //posizione
    renderer.translate(2*l*2, -2*l, 0.0f);          //accentra
    renderer.rotate(nextBrickRotation, 1, 1, 1);    //ruota
    renderer.translate(-2*l*2, +2*l, 0.0f);         //decentra
    
    if(nextBrick != NULL) {
        for(int i=0; i<4; i++) {
            for(int j=0; j<4; j++) {
                if(nextBrick->getBodyValue(i,j) != 0)
                    drawColoredCube(l, colorFromId(nextBrick->getID()));
                renderer.translate(2*l, 0.0f, 0.0f);
            }
            renderer.translate(-(2*l*4), -(2*l), 0.0f);
        }
    }
    
    //disegna cubi eliminati
    for(Eliminated3dCube* elem : freeBrick3dCube) {
        renderer.popMatrix();
        renderer.pushMatrix();
        
        renderer.translate(elem->getXreal(), elem->getYreal(), elem->getZreal());
        renderer.rotate(elem->getRotation(), 1.0f, 0.0f, 0.0f);
        drawColoredCube(l, colorFromId(elem->getID()));
    }    
    
    renderer.popMatrix();

    
    renderer.pushMatrix();
    drawFieldLimits();    
    renderer.popMatrix();    
}

void SysTetris::fallBrick() {
    currentBrick->setBodyCubesSpeed(Brick::VERTICAL);
    
    int xtmp = currentBrick->getX();
    int ytmp = currentBrick->getY()+1;
    
    while(ytmp <FIELD_H && currentBrick->checkPos( xtmp, ytmp,field)) {
        currentBrick->setX(xtmp);
        currentBrick->setY(ytmp);
        ytmp++;
    }

    score+=10;
    currentBrick->saveOnField(field);
    checkFullLines();
        
    createBrick();
}

void SysTetris::rotateBrick() {
    
    currentBrick->rotatedCheckPos(field);
}

void SysTetris::createBrick() {

    if(currentBrick != NULL)
        delete currentBrick;
    
    currentBrick = nextBrick;
    nextBrick = newBrick();
    
    if(!currentBrick->checkPos(currentBrick->getX(),currentBrick->getY(),field)){
        switchPause();
        gameOver=true;
        currentBrick->setToDraw(false);
    }    
}


Brick * SysTetris::newBrick() {

    Brick *nBrick;
     
    switch (rand() % 7+1) {
        case 1:
            nBrick = new Quad(5);
            break;
        case 2:
            nBrick = new Bar(5);
            break;
        case 3:
            nBrick = new TBar(5);
            break;            
        case 4:
            nBrick = new LBar(5);
            break;            
        case 5:
            nBrick = new RLBar(5);
            break;
        case 6:
            nBrick = new ZBar(5);
            break;
        case 7:
            nBrick = new RZBar(5);
            break;            
    }
    
    return nBrick;
}

COLOR SysTetris::colorFromId(int id) {
    switch (id) {
        case 1:
            return { 1.0f, 1.0f, 0.0f, 0.2f};
        case 2:
            return { 0.0f, 1.0f, 0.9f, 0.2f};
        case 3:
            return { 1.0f, 0.0f, 1.0f, 0.2f};           
        case 4:
            return { 0.0f, 0.0f, 1.0f, 0.2f};            
        case 5:
            return { 1.0f, 0.5f, 0.0f, 0.2f};
        case 6:
            return { 0.0f, 1.0f, 0.0f, 0.2f};
        case 7:
            return { 1.0f, 0.0f, 0.0f, 0.2f};
        default:
            return { 1.0f, 1.0f, 1.0f, 0.2f};
    }
}

void SysTetris::checkFullLines() {   
    int k=0;
    
    for(int i=0; i< FIELD_H; i++) {
        bool lineaPiena =true;
        for(int j=0;lineaPiena && j<FIELD_W; j++) {
            if(field[i][j] == NULL)
                lineaPiena=false;
        }
        if(lineaPiena) {
            toRemove[i] = true;
            k = k+1;
        }
    }

    score += 100*k;
    
    removeLines();
}

void SysTetris::removeLines() {

    for(int i=0; i<FIELD_H; i++) {
        if(!toRemove[i])
            continue;
        
        for(int j=0; j<FIELD_W; j++) {
            Brick3dCube *src= field[i][j];
            
            if(src != NULL) {
                float x = src->getX()*2*l;
                float y = -src->getY()*2*l;

                Eliminated3dCube *tmp= new Eliminated3dCube(src->getID(), x,y,0,l);
                delete src;

                freeBrick3dCube.push_front(tmp);
            }
        }
        
        removeLine(i);
        toRemove[i] = false;
    }
}


void SysTetris::removeLine(int n) {
    if(n<1)
        return;
    
    copyLine(n-1,n);
    removeLine(n-1);
}

bool SysTetris::copyLine(int s, int d) {
    if(s<0 || s>=FIELD_H || d<0 || d>=FIELD_H)
        return false;
    
    //MEMORY LEAK
    for(int i=0; i<FIELD_W; i++) {
        field[d][i] = field[s][i];
    }
    
    return true;
}

void SysTetris::addFallSpeed(bool s) {

    if(s)
        AdditionFallSpeed = 70;
    else
        AdditionFallSpeed =0;
}

void SysTetris::drawFieldLimits() {
    Renderer& renderer = Renderer::getInstance();
    
    COLOR col = backColor;
    col.a = 0.20f;
        
    renderer.translate(-l, l, 0);
    
    // background - gradient from transparent top to colored bottom
    renderer.drawGradientQuad(
        0, 0,                           // vertex 1 (top-left)
        2*l*FIELD_W, 0,                 // vertex 2 (top-right)
        2*l*FIELD_W, -l*2*FIELD_H,      // vertex 3 (bottom-right)
        0, -l*2*FIELD_H,                // vertex 4 (bottom-left)
        0, 0, 0, 0,                     // color 1 (transparent)
        0, 0, 0, 0,                     // color 2 (transparent)
        col.r, col.g, col.b, col.a,    // color 3
        col.r, col.g, col.b, col.a     // color 4
    );
    
    // left gradient
    renderer.drawGradientQuad(
        0, 0,                           // vertex 1
        0, -l*2*FIELD_H,                // vertex 2
        -4*l, -l*2*FIELD_H,             // vertex 3
        -4*l, 0,                        // vertex 4
        0, 0, 0, 0,                     // color 1
        col.r, col.g, col.b, col.a,    // color 2
        0, 0, 0, 0,                     // color 3
        0, 0, 0, 0                      // color 4
    );
    
    // bottom gradient
    renderer.drawGradientQuad(
        0, -l*2*FIELD_H,                // vertex 1
        l*2*FIELD_W, -l*2*FIELD_H,      // vertex 2
        l*2*FIELD_W, -l*2*FIELD_H-l*4,  // vertex 3
        0, -l*2*FIELD_H-l*4,            // vertex 4
        col.r, col.g, col.b, col.a,    // color 1
        col.r, col.g, col.b, col.a,    // color 2
        0, 0, 0, 0,                     // color 3
        0, 0, 0, 0                      // color 4
    );
    
    // bottom left gradient
    renderer.drawGradientQuad(
        -l*4, -l*2*FIELD_H,             // vertex 1
        0, -l*2*FIELD_H,                // vertex 2
        0, -l*2*FIELD_H -l*4,           // vertex 3
        -l*4, -l*2*FIELD_H-l*4,         // vertex 4
        0, 0, 0, 0,                     // color 1
        col.r, col.g, col.b, col.a,    // color 2
        0, 0, 0, 0,                     // color 3
        0, 0, 0, 0                      // color 4
    );
    
    renderer.translate(l*2*FIELD_W, 0, 0);
    
    // right gradient
    renderer.drawGradientQuad(
        0, 0,                           // vertex 1
        0, -l*2*FIELD_H,                // vertex 2
        4*l, -l*2*FIELD_H,              // vertex 3
        4*l, 0,                         // vertex 4
        0, 0, 0, 0,                     // color 1
        col.r, col.g, col.b, col.a,    // color 2
        0, 0, 0, 0,                     // color 3
        0, 0, 0, 0                      // color 4
    );
    
    // bottom right gradient
    renderer.drawGradientQuad(
        l*4, -l*2*FIELD_H,              // vertex 1
        0, -l*2*FIELD_H,                // vertex 2
        0, -l*2*FIELD_H -l*4,           // vertex 3
        l*4, -l*2*FIELD_H-l*4,          // vertex 4
        0, 0, 0, 0,                     // color 1
        col.r, col.g, col.b, col.a,    // color 2
        0, 0, 0, 0,                     // color 3
        0, 0, 0, 0                      // color 4
    );

}

void SysTetris::updateBackColor(float dt) {
    static float vel=2;
    
    COLOR nextCol = colorFromId(currentBrick->getID());
    
    if( backColor.r == nextCol.r && 
        backColor.g == nextCol.g && 
        backColor.b == nextCol.b    )
        return;
    
    
    float delta = 0.001;
    float dr = fabs(backColor.r - nextCol.r);
    float dg = fabs(backColor.g - nextCol.g);
    float db = fabs(backColor.b - nextCol.b);
    
    if(dr > delta)
        backColor.r > nextCol.r ? 
            backColor.r -= dr*vel*dt :  backColor.r += dr*vel*dt;
    else
        backColor.r = nextCol.r;
    
    if(dg > delta)
        backColor.g > nextCol.g ? 
            backColor.g -= dg*vel*dt :  backColor.g += dg*vel*dt;
    else
        backColor.g = nextCol.g;
    
    if(db > delta)
        backColor.b > nextCol.b ? 
            backColor.b -= db*vel*dt :  backColor.b += db*vel*dt;
    else
        backColor.b = nextCol.b;
    

}

void SysTetris::keypressed(SDL_Event& ev) {

    if(!pause) {
        if(ev.key.keysym.sym == SDLK_LEFT) {
            Left =true;
            MinTimeMove =0;
        } if(ev.key.keysym.sym == SDLK_RIGHT) {
            Right=true;
            MinTimeMove =0;
        } if(ev.key.keysym.sym == SDLK_DOWN)
            addFallSpeed(true);  
        if(ev.key.keysym.sym == SDLK_UP)
            rotateBrick(); 
        if(ev.key.keysym.sym == SDLK_SPACE)
            fallBrick(); 
    }
    if( ev.key.keysym.sym == SDLK_p || 
        (gameOver && ev.key.keysym.sym == SDLK_RETURN) )
        switchPause();
}

void SysTetris::keyrelased(SDL_Event& ev) {
    
    if(ev.key.keysym.sym == SDLK_LEFT)
        Left =false;
    if(ev.key.keysym.sym == SDLK_RIGHT)
        Right =false;
    if(ev.key.keysym.sym == SDLK_DOWN)
        addFallSpeed(false);
}

int SysTetris::getFieldCount() {
    int count=0;
    for(int i=0 ; i<FIELD_H ; i++) {
        for(int j=0; j<FIELD_W; j++) {
            if(field[i][j] != NULL) {
                count++;
            }
        }
    }
    return count;
}