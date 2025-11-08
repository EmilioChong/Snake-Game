#pragma once
#include <vector>

enum Direction {
        LEFT,
        RIGHT,
        UP,
        DOWN,
        NONE
    };

class Snake {

private:
    std::vector<std::vector<int>> body;
    Direction direction;
    int boardSizeWidth, boardSizeHeight;
    int segmentSize;
    bool crashed;
    int score; // added a score variable

    bool speedBoost; // declaring the speedBoost variable
    bool betterAppleBoost; // declaring the betterAppleBoost variable
    bool godModeBoost; // declaring the godModeBoost variable

public:
    Snake(int segmentSize, int boardSizeW, int boardSizeH);
    ~Snake();

    void update();
    void draw();
    void changeDirection(Direction d);
    void checkSelfCrash();
    void grow();
    void shrink(); //does the opposite of grow, implemented in snake.cpp
    bool isCrashed() {
        return this->crashed;
    }
    std::vector<int> getHead() {
        return this->body[0];
    }
    std::vector<int> getTail() {
        return this->body[this->body.size() - 1];
    }
    std::vector<std::vector<int>> getBody() {
        return this->body;
    }

    int getScore() { 
        return this-> score;
    }  //the getter for the score variable

    void updateScore(int points) {
        this->score += points; //adds the entered amount of points to the score (usually 10)
    } //will allow changes to the score, called in the update game and key pressed setions of the game state.
    
    void setScore(int p) {
        this->score = p;
    } // will set the points to a new amount, called in the reset game state section as 0.

    // Getter and Setter for the new speedBoost bool variable

    bool getSpeedBoost() {
        return speedBoost;
    }

    void setSpeedBoost(bool speedBoost) {
        this->speedBoost = speedBoost;
    }

    // Getter and Setter for the betterAppleBoost bool variable

    bool getBetterAppleBoost() {
        return betterAppleBoost;
    }

    void setBetterAppleBoost(bool betterAppleBoost) {
        this->betterAppleBoost = betterAppleBoost;
    }

    // Getter and Setter for the godModeBoost bool variable 

    bool getGodModeBoost() {
        return godModeBoost;
    }

    void setGodModeBoost(bool godModeBoost) {
        this->godModeBoost = godModeBoost;
    }
};
