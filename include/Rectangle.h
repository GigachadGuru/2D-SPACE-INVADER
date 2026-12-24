#pragma once
#include <SDL3/SDL.h>

class Rectangle{
public:
    Rectangle(const SDL_Rect& rect):rect(rect),posX(rect.x),posY(rect.y),initialX(rect.x),initialY(rect.y){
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
                fmt,nullptr,r,g,b,a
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
    void rePos(){
        rect.x = initialX;
        rect.y = initialY;
        posX = initialX;
        posY = initialY;
        xspeed= 1;
    }
    void reverse(){
        xspeed*=-1;
    }
    void displaceX(float x){
        posX += x*xspeed;
        rect.x = posX;
    }
    void displaceY(float y){
        posY+=y;
        rect.y=posY;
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
    SDL_Color Color{255,255,255,1};
    float posX;
    float posY;
    bool isWithinRect(int x,int y){
        int X = GetX();
        int Y = GetY();
        if(x>X && x<X + GetW() && y>Y && y< Y + GetH())return true;
        return false;
    }
    int xspeed{+1};
    int initialX;
    int initialY;
};