#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"
#include<vector>
#include<memory>
#include<SDL3/SDL_surface.h>

class UI;

class GameOver{
public:
    GameOver(){
        overYesScreen = SDL_LoadBMP("./assets/over_yes.bmp");
        overNoScreen = SDL_LoadBMP("./assets/over_no.bmp");
    }
    void Render(SDL_Surface*surface){
        if(currChoice == choice::Yes){
            SDL_BlitSurface(overYesScreen,nullptr,surface,nullptr);
        }
        else{
            SDL_BlitSurface(overNoScreen,nullptr,surface,nullptr);
        }
    }   
    UI::Screen handleEvent(SDL_Event & e){
        if(e.type==SDL_EVENT_KEY_DOWN){
            if(e.key.key == SDLK_LEFT || e.key.key==SDLK_RIGHT){
                currChoice = currChoice==choice::Yes?choice::No:choice::Yes;
            }
            if(e.key.key == SDLK_RETURN){
                if(currChoice==choice::No)
                {
                    SDL_Event event{.type=SDL_EVENT_QUIT};
                    SDL_PushEvent(&event);
                }
                else
                {
                    return UI::Screen::Game;
                }
            }
            return UI::Over;
        }
    }
private:
    SDL_Surface * overYesScreen{nullptr};
    SDL_Surface * overNoScreen{nullptr};
    enum choice{
        Yes,No
    };
    choice currChoice{choice::Yes};

};

