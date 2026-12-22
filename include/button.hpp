#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"

class Button:public Rectangle{
public:
    Button(const SDL_Rect & rect):Rectangle{rect}{
        
    }
    void Render(SDL_Surface* surface){
            Rectangle::SetColor({255,255,255,1});
            Rectangle::Render(surface);
    }
    void HandleQuitEvent(SDL_Event &e){
        Rectangle::HandleEvent(e);
        if(Rectangle::isMouseHovering && e.type==SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button==SDL_BUTTON_LEFT){
            SDL_Event event{.type = SDL_EVENT_QUIT};
            SDL_PushEvent(&event);
        }
    }

};