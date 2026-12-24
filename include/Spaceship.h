#pragma once
#include<SDL3/SDL.h>
#include "Window.hpp"
#include "missile.hpp"
#include "batallion.hpp"

#define MAX_LIVES 3

enum Color{
    Green, Yellow,Red
};


class SpaceShip{
public :
    SpaceShip(int x,int y):currPos{x,y}{
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x,y,10,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-20,y+10,52,5}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-22,y+15,56,10}));
        Components.emplace_back(std::make_unique<Rectangle>(SDL_Rect{x-30,y+25,72,10}));
        setColor();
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
    bool hit(){
        lives--;
        if(lives<=0){
            return true;
        }
        else{
            setColor();
        }
        return false;

    }
    std::pair<int,int> getShipPos(){
        return currPos;
    }
    void setColor(){
        if(lives==MAX_LIVES){
            for(auto&comp:Components){
                comp->SetColor({0,255,0,255});
            }
        }
        else if(lives==MAX_LIVES -1){
            for(auto&comp:Components){
                comp->SetColor({255,255,255,255});
            }
        }   
        else if(lives==MAX_LIVES-2){
            for(auto&comp:Components){
                comp->SetColor({255,0,0,255});
            }
        }
    }
    bool isWithinBox(std::pair<int,int>ammoPos){
        int X = currPos.first;
        int Y = currPos.second;
        int x = ammoPos.first;
        int y = ammoPos.second;
        if(x>X-30 && x<=X+42 && y<=Y+35 && y>Y) {return true;}
        return false;
    }
    ~SpaceShip(){
        for(auto&comp:Components){
            comp.reset();
        }
        for(auto&ammo:Ammos){
            ammo.reset();
        }
    }
private:
    std::vector<std::unique_ptr<Rectangle>> Components;
    int height{40};
    int width;
    bool right{true};
    int lives{MAX_LIVES};
    std::pair<int,int> currPos;
    std::vector<std::unique_ptr<missile>>Ammos;
};