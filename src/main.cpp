#include<iostream>
#include<SDL3/SDL.h>
#include "../include/UI.h"
#include "../include/Window.hpp"
#include<cstdint>

int main(){
    SDL_Init(SDL_INIT_VIDEO);
    Window GameWindow;
    UI UIManager(&GameWindow);

    SDL_Event event;
    bool isRunning{true};
    uint32_t now;
    uint32_t prev = SDL_GetTicks();
    while(isRunning){
        while(SDL_PollEvent(&event)){
            UIManager.HandleEvent(event);
            if(event.type==SDL_EVENT_QUIT){
                isRunning = false;
            }
        }
        GameWindow.Render();
        UIManager.Render(GameWindow.GetSurface());
        now = SDL_GetTicks();
        UIManager.Update((now - prev)/1000.0f);
        now = prev;
        prev = SDL_GetTicks();
        GameWindow.Update();
    }
}