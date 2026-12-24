#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"
#include<vector>
#include<memory>
class Alien{
public:
    Alien(int x,int y){

        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x,y,10,10}));//left ear
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+60,y,10,10}));//right ear
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+10,y+10,50,10}));//forhead
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x,y+20,20,10}));//Left lashes

        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+30,y+20,10,10}));//nose

        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+50,y+20,20,10}));//right lash
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-10,y+30,90,10}));//mouth
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+10,y+40,10,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+20,y+50,10,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+50,y+40,10,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x+40,y+50,10,10}));

    }
    void Render(SDL_Surface* surface){
        for(auto&comp:Components){
            comp->SetColor({255,255,255,1});
            comp->Render(surface);
        }
    }
    void HandleEvent(SDL_Event &event){

    }
    void displaceX(float x){
        for(auto&comp:Components){
            comp->displaceX(x);
        }
    }

    void displaceY(float y){
        for(auto&comp:Components){
            comp->displaceY(y);
        }
    }
    void reverse(){
        for(auto&comp:Components){
            comp->reverse();
        } 
    }
    void rePos(){
        for(auto&comp:Components){
            comp->rePos();
        }
    }
private:
    std::vector<std::unique_ptr<Rectangle>> Components;
};