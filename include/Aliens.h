#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"
#include<vector>
#include<memory>
#include<missile.hpp>
#include "Spaceship.h"

class Alien{
public:
    Alien(int x,int y):InitialPosX(x),InitialPosY(y),currPos({x,y}){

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
        for(auto&ammo:ammos){
            if(ammo)
            ammo->Render(surface);
        }

    }
    void HandleEvent(SDL_Event &event){

    }
    void displaceX(float x){
        for(auto&comp:Components){
            comp->displaceX(x);
        }
        currPos.first = Components[0]->GetX();
    }

    void displaceY(float y){
        for(auto&comp:Components){
            comp->displaceY(y);
        }
        currPos.second = Components[0]->GetY();
    }
    void reverse(){
        for(auto&comp:Components){
            comp->reverse();
        } 
    }
    void rePos(){
        for(auto&comp:Components){
            comp->rePos();
            currPos.first = InitialPosX;
            currPos.second = InitialPosY;
        }
    }
    void MoveMissiles(SpaceShip *player){
        for(auto&ammo:ammos)
        {
            if(ammo)
            {
                ammo->displaceY(+10);
                if(player && player->isWithinBox(ammo->getPos()))
                {
                    ammo = nullptr;
                    player->hit();

                }
            }
            
        }
    }
    void shoot(){
        ammos.emplace_back(missile(currPos.first+35,currPos.second+20));
    }
    bool isWithinBox(std::pair<int,int>ammoPos){
        int X = currPos.first;
        int Y = currPos.second;
        int x = ammoPos.first;
        int y = ammoPos.second;
        if(x>X-10 && x<=X+80 && y<=Y+60 && y>Y) {return true;}
        return false;
    }
    ~Alien(){
        for(auto&comp:Components){
            comp.reset();
        }
    }
private:
    std::vector<std::unique_ptr<Rectangle>> Components;
    std::vector<std::unique_ptr<missile>>ammos;
    std::pair<int,int>currPos;
    int InitialPosX;
    int InitialPosY;
};