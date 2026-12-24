#pragma once
#include<SDL3/SDL.h>
#include "Aliens.h"
#include "Spaceship.h"
#include<vector>
#include<memory>
#include "button.hpp"
#include "Window.hpp"
#include "batallion.hpp"
#include "GameOver.hpp"

class UI{
public:
    UI(Window*window):window(window),player(window->GetWidth()/2 - 31,window->GetHeight()-50){
    }
    void Render(SDL_Surface* surface){
        switch(screen){
            case Screen::Game:
                for(auto&alien:batalion.Enemies){
                alien->Render(surface);
                }
                player.Render(surface);
                Quit.Render(surface);
                break;
            case Screen::Over:
                overWindow.Render(surface);
                Quit.Render(surface);
                break;
        };

    }
    enum Screen{
        Game,Over,Start
    };
    void HandleEvent(SDL_Event & event){
        for(auto&alien:batalion.Enemies){
            alien->HandleEvent(event);
        }
        player.HandleEvent(event,window);
        Quit.HandleQuitEvent(event);
        screen = overWindow.handleEvent(event);
    }
    void MoveBatallion(){
        
        if(batalion.RightMost>=window->GetWidth() && batalion.xspeed>0|| batalion.LeftMost<=10 && batalion.xspeed<0){
            batalion.reverse();
            elapsed= -0.5;
            batalion.MoveY();
            if(batalion.Bottom>= window->GetHeight()){
                screen = Screen::Over;
            }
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
    Window * window;
    Battalion batalion;
    SpaceShip player;
    
    float elapsed{0};
    float interval{1};
    Button Quit{{window->GetWidth()-40,5,30,30}};
    Screen screen{Game};
    GameOver overWindow;
    
};