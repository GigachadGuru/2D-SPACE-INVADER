#pragma once
#include<SDL3/SDL.h>
#include "./Rectangle.h"
#include<vector>
#include<memory>
#include "Aliens.h"
#include<random>
class Battalion{
public: 
    Battalion(){
        int colNum{8};
        int rowNum{4};
        for(int row{0};row<rowNum;row++){
            for(int col{0};col<colNum;col++){
                Enemies.emplace_back(std::make_unique<Alien>(10+col*100,10+row*100));
            }
        }
        RightMost = 10+ colNum*100;
        LeftMost = 10 ;
        Bottom = 10 + rowNum*100;
    }
    void displaceX(float x){
        RightMost+= x*xspeed;
        LeftMost+=x*xspeed;
    }
    void reverse(){
        for(auto&alien:Enemies){
            if(alien)
            alien->reverse();
        }
        xspeed*=-1;
    }
    void MoveBatallion(){
        for(auto&alien:Enemies){
            if(alien)
            alien->displaceX(40);
        }
        displaceX(40.0f);
    }
    void rePos(){
        for(auto&alien: Enemies){
            if(alien)
            alien->rePos();
        }
        RightMost = 10+ 8*100;
        LeftMost = 10 ;
        Bottom = 10 + 4*100;
        xspeed = 1;
    }
    void displaceY(){
        Bottom+=60;
    }
    void MoveY(){
        displaceY();
        for(auto&alien:Enemies){
            if(alien)
            alien->displaceY(60);
        }
    }
    void AlienShoot(){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<size_t> dist(0, Enemies.size() - 1);        
        auto& alien = Enemies[dist(gen)];
        if(alien)alien->shoot();
    }
    std::vector<std::unique_ptr<Alien>>Enemies;
    float RightMost;
    float LeftMost;
    float Bottom;
    int xspeed{+1};
    
};