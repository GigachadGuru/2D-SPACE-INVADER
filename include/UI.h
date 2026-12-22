#pragma once
#include<SDL3/SDL.h>
#include "Aliens.h"
#include "Spaceship.h"
#include<vector>
#include<memory>
#include "button.hpp"
#include "Window.hpp"

class UI{
public:
    UI(Window*window):window(window){
        int rowNum{8};
        int colNum{4};
        for(int row{0};row<rowNum;row++){
            for(int col{0};col<colNum;col++){
                Enemies.emplace_back(std::make_unique<Alien>(10+row*100,10+col*100));
            }
        }
    }
    void Render(SDL_Surface* surface){
        for(auto&alien:Enemies){
            alien->Render(surface);
        }
        player.Render(surface);
        Quit.Render(surface);
    }
    void HandleEvent(SDL_Event & event){
        for(auto&alien:Enemies){
            alien->HandleEvent(event);
        }
        player.HandleEvent(event);
        Quit.HandleQuitEvent(event);
    }
private:
    std::vector<std::unique_ptr<Alien>>Enemies;
    SpaceShip player;
    Window * window;
    Button Quit{{window->GetWidth()-40,5,30,30}};
};