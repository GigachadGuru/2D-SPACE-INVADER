#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"
#include<vector>
#include<memory>
#include<SDL3/SDL_surface.h>
class GameOver{
public:
    GameOver(){
        overYesScreen = SDL_LoadBMP("../assets/over_yes.bmp");
        overNoScreen = SDL_LoadBMP("../assets/over_no.bmp");
    }
    void Render(SDL_Surface*surface){
        if(currChoice == choice::Yes){
            SDL_BlitSurface(overYesScreen,nullptr,surface,nullptr);
        }
        else{
            SDL_BlitSurface(overNoScreen,nullptr,surface,nullptr);
        }
    }   
    void handleEvent(SDL_Event & e){

    }
private:
    SDL_Surface * overYesScreen{nullptr};
    SDL_Surface * overNoScreen{nullptr};
    enum choice{
        Yes,No
    };
    choice currChoice{choice::Yes};

};

