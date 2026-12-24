#pragma once
#include<SDL3/SDL.h>
#include "Rectangle.h"

class missile{
public:
    missile(int x ,int y):ammo({x,y,5,20}),currPos({x,y}){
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
        currPos.second+=y;
    }
    int getHeight(){
        return 20;
    }
    std::pair<int,int> getPos(){
        return currPos;
    }
private:    
    Rectangle ammo;
    std::pair<int,int>currPos;
};