#pragma once

#include "State.h"
#include "Snake.h"
#include "ofMain.h"

class LoseState : public State {

    public: 
    int finalScore;
    LoseState();
    ~LoseState();
    void reset();
    void update();
    void draw();
    void keyPressed(int key);

    int getFinalScore(){ 
        return finalScore;
    }
    void setFinalScore(int score) {
        finalScore = score;
    }
};