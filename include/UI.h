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
#include "screens.hpp"
class UI{
public:
    UI(Window*window):window(window)
    {
        player = new SpaceShip(window->GetWidth()/2 - 31,window->GetHeight()-50);
    }
    void Render(SDL_Surface* surface){
        switch(screen){
            case Screen::Game:
                for(auto&alien:batalion.Enemies){
                    if(alien)
                    alien->Render(surface);
                }
                if(player)player->Render(surface);
                Quit.Render(surface);
                break;
            case Screen::Over:
                overWindow.Render(surface);
                Quit.Render(surface);
                break;
        };

    }
    
    void HandleEvent(SDL_Event & event){
        for(auto&alien:batalion.Enemies){
            if(alien)
            alien->HandleEvent(event);
        }
        if(player)player->HandleEvent(event,window);
        Quit.HandleQuitEvent(event);
        Screen wasScreen = screen;
        overWindow.handleEvent(event,screen);
        if(wasScreen==Screen::Over && screen==Screen::Game){
            batalion.rePos();
        }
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
        elapsedForMissile+=dt;
        if(elapsed>=interval){
            elapsed = 0.0f;
            MoveBatallion();
            batalion.AlienShoot();
        }
        if(elapsedForMissile>=intervalForMissile){
            elapsedForMissile=0;
            if(player)player->MoveMissiles(batalion);
            for(auto&alien:batalion.Enemies){
                if(alien)
                {
                    for(auto&ammo:alien->GetAmmos())
                    {
                        if(ammo)
                        {
                            ammo->displaceY(+10);
                            if(player && player->isWithinBox(ammo->getPos()))
                            {
                                ammo = nullptr;
                                if(player->hit()){
                                    screen = Screen::Over;
                                }
                            }
                        }
                    }
                    
                }
            }
        }
    }
private:
    Window * window;
    Battalion batalion;
    SpaceShip *player;
    float elapsedForMissile{0};
    float intervalForMissile{0.2f};
    float elapsed{0};
    float interval{1};
    Button Quit{{window->GetWidth()-40,5,30,30}};
    Screen screen{Screen::Game};
    GameOver overWindow;
    
};