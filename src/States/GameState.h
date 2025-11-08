#pragma once

#include "State.h"
#include "Snake.h"
#include "ofMain.h"
#include "Obstacle.h"

class GameState : public State {
    public:
        GameState();
        ~GameState();
        void reset();
        void update();
        void draw();
        void keyPressed(int key);
        void foodSpawner();
        void drawFood();
        void drawStartScreen();
        void drawLostScreen();
        void drawBoardGrid();

        // creating recursive function to check if snake crashes into obstacle
        bool checkObstacleCrash(vector<Obstacle> obstacles, Snake* snake); 

        void intercepted(); //can check if the food position and obstacle position is the same
        bool hasIntercepted = false; //variable changes according to the result of intercepted() 

        ofSoundPlayer music; //a class made by vscode to play sounds, implemented in game state constructor

        Snake* snake;
        std::vector<Obstacle> obstacles; //make a vector of obstacles to make adding multiple obstacles easier
        
        bool foodSpawned = false;

        int currentFoodX;
        int currentFoodY;

        int boardSizeWidth, boardSizeHeight;
        int cellSize; // Pixels

        float appleSpawnTime;

        // moved the boostDuration and boostStartTime variables over here, since they don't change in any case

        float boostDuration = 15; // end all boosts at 15 seconds, since they all last for 15s
        float boostStartTime = 0; // boost start time, since all start at zero
};