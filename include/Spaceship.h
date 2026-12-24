#pragma once
#include<SDL3/SDL.h>
#include "Window.hpp"
#include "missile.hpp"
#include "batallion.hpp"
class SpaceShip{
public :
    SpaceShip(int x,int y):currPos{x,y}{
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x,y,10,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-20,y+10,52,5}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-22,y+15,56,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-30,y+25,72,10}));
    }
    void Render(SDL_Surface* surface){
        for(auto&comp:Components){
            comp->Render(surface);
        }
        for(auto&ammo:Ammos){
            if(ammo)
            ammo->Render(surface);
        }
    }
    void HandleEvent(SDL_Event & event,Window*window){
        if(event.type==SDL_EVENT_KEY_DOWN){
            if(event.key.key==SDLK_RIGHT ){
                if(currPos.first<=window->GetWidth()-42)
                {
                    if(!right){
                        right = !right;
                        for(auto&comp:Components){
                            comp->reverse();
                        }    
                    };
                    currPos.first+=5;
                    for(auto&comp:Components){
                        comp->displaceX(5);
                    }
                }
            }
            else if(event.key.key ==SDLK_LEFT){
                if(currPos.first>=30)
                {
                    if(right){
                        right = !right;
                        for(auto&comp:Components){
                            comp->reverse();
                        }    
                    };
                    currPos.first-=5;
                    for(auto&comp:Components){
                        comp->displaceX(5);
                    }
                }
            }
            else if(event.key.key == SDLK_SPACE){
                Ammos.emplace_back(std::make_unique<missile>(missile(currPos.first+2,currPos.second-20)));
            }
        }
    }
    void MoveMissiles(Battalion&batalion){
        for(auto&ammo:Ammos){
            if(ammo)
            {
                ammo->displaceY(-60);
                for(auto&alien:batalion.Enemies)
                {
                    if(alien && alien->isWithinBox(ammo->getPos()))
                    {
                        alien = nullptr;//runs the destructor
                        ammo = nullptr;
                        break;
                    }
                }
            }
        }
    }
    std::pair<int,int> getShipPos(){
        return currPos;
    }
private:
    std::vector<std::unique_ptr<Rectangle>> Components;
    int height{40};
    int width;
    bool right{true};
    std::pair<int,int> currPos;
    std::vector<std::unique_ptr<missile>>Ammos;
};