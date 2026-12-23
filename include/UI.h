#pragma once
#include<SDL3/SDL.h>
#include "Aliens.h"
#include "Spaceship.h"
#include<vector>
#include<memory>
#include "button.hpp"
#include "Window.hpp"
#include "batallion.hpp"
class UI{
public:
    UI(Window*window):window(window){
        
    }
    void Render(SDL_Surface* surface){
        for(auto&alien:batalion.Enemies){
            alien->Render(surface);
        }
        player.Render(surface);
        Quit.Render(surface);
    }
    void HandleEvent(SDL_Event & event){
        for(auto&alien:batalion.Enemies){
            alien->HandleEvent(event);
        }
        player.HandleEvent(event);
        Quit.HandleQuitEvent(event);
    }
    void MoveBatallion(){
        
        if(batalion.RightMost>=window->GetWidth()){
            batalion.reverse();
            elapsed= -1;
            batalion.MoveY();
        }
        else{
            batalion.MoveBatallion();
        }
        if(batalion.LeftMost<=10){
            batalion.reverse();
            elapsed= -1;
            batalion.MoveY();
            
        }
        else{
            batalion.MoveBatallion();
        }
    }
    void Update(float dt){
        elapsed+=dt;
        if(elapsed>=interval){
            elapsed = 0.0f;
            MoveBatallion();
        }
    }
private:
    Battalion batalion;
    SpaceShip player;
    Window * window;
    float elapsed{0};
    float interval{1};
    Button Quit{{window->GetWidth()-40,5,30,30}};
};