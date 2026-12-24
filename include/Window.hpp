#pragma once
#include<SDL3/SDL.h>
#include<cstdint>
#include<iostream>

class Window{
public:
    Window(){
        SDL_PropertiesID props{SDL_CreateProperties()};
        SDL_SetStringProperty(
            props,
            SDL_PROP_WINDOW_CREATE_TITLE_STRING,
            "Hello Window"
        );
        SDL_SetNumberProperty(props,
            SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER,
            GetWidth()
        );
        SDL_SetNumberProperty(props,
            SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER,
            GetHeight()
        );
        SDL_SetNumberProperty(props,
            SDL_PROP_WINDOW_CREATE_X_NUMBER,
            SDL_WINDOWPOS_CENTERED
        );
        SDL_SetNumberProperty(props,
            SDL_PROP_WINDOW_CREATE_Y_NUMBER,
            SDL_WINDOWPOS_CENTERED
        );
        SDLWindow = SDL_CreateWindowWithProperties(props
        );
    }
    void Render(){
        const SDL_PixelFormatDetails* fmt{SDL_GetPixelFormatDetails(
            GetSurface()->format
        )};

        SDL_FillSurfaceRect(
            GetSurface(),
            nullptr,
            SDL_MapRGBA(
                fmt,nullptr,40,40,40,255
            )
        );
    }
    void Update(){
        SDL_UpdateWindowSurface(SDLWindow);
    }

    SDL_Surface* GetSurface(){
        return SDL_GetWindowSurface(SDLWindow);
    }
    int GetWidth(){return 1300;}
    int GetHeight(){return 700;}

    //copy disabled
    Window(Window&window) = delete;
    Window& operator=(Window&window) = delete;

    ~Window(){
        if(SDLWindow && SDL_WasInit(SDL_INIT_VIDEO)){
            SDL_DestroyWindow(SDLWindow);
        }
        else{
            std::cout<<"--------- Skippping SDL_DestroyWindow() --------"<<std::endl;
        }
    }
    
private:
    SDL_Window * SDLWindow{nullptr};
};