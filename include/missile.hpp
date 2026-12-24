#pragma once
#include<SDL3/SDL.h>
#include "Rectangle.h"

class missile{
public:
    missile(int x ,int y):ammo({x,y,5,20}){
    }
    void Render(SDL_Surface* surface){
        ammo.Render(surface);
    }
    void HandleEvent(){

    }
    ~missile(){

    }
    void displaceY(int y){
        ammo.displaceY(y);
    }
    int getHeight(){
        return 20;
    }
private:    
    Rectangle ammo;
};