#pragma once
#include <SDL3/SDL.h>

class Rectangle{
public:
    Rectangle(const SDL_Rect& rect):rect(rect){
    }

    void Render(SDL_Surface* surface){
        auto [r,g,b,a] = Color;
        const SDL_PixelFormatDetails* fmt{SDL_GetPixelFormatDetails(
            surface->format
        )};

        SDL_FillSurfaceRect(
            surface,
            &rect,
            SDL_MapRGBA(
                fmt,nullptr,255,255,255,255
            )
        );
        
    }

    void HandleEvent(SDL_Event & e){
        if(e.type== SDL_EVENT_MOUSE_MOTION){

            isMouseHovering = isWithinRect(
                (int)e.motion.x,(int)e.motion.y
            );
        }
    }
    void displaceX(int x){
        rect.x += x;
    }
    void displaceY(int y){
        rect.y+=y;
    }
    int GetX(){
        return rect.x;
    }
    int GetY(){
        return rect.y;
    }
    int GetW(){
        return rect.w;
    }
    int GetH(){
        return rect.h;
    }
    void SetColor(SDL_Color color){
        Color = color;
    }
    SDL_Color GetColor(){
        return Color;
    }
protected:
    bool isMouseHovering{false};
private:
    SDL_Rect rect;
    SDL_Color Color;
    bool isWithinRect(int x,int y){
        int X = GetX();
        int Y = GetY();
        if(x>X && x<X + GetW() && y>Y && y< Y + GetH())return true;
        return false;
    }
};