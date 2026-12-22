#include<iostream>
#include<SDL3/SDL.h>
#include "../include/UI.h"
#include "../include/Window.hpp"


int main(){
    SDL_Init(SDL_INIT_VIDEO);
    Window GameWindow;
    UI UIManager(&GameWindow);

    SDL_Event event;
    bool isRunning{true};

    while(isRunning){
        while(SDL_PollEvent(&event)){
            UIManager.HandleEvent(event);
            if(event.type==SDL_EVENT_QUIT){
                isRunning = false;
            }
        }
        GameWindow.Render();
        UIManager.Render(GameWindow.GetSurface());
        GameWindow.Update();
    }
}