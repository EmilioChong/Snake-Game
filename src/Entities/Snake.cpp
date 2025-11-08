#include "Snake.h"
#include "ofMain.h"

Snake::Snake(int segmentSize, int boardSizeW, int boardSizeH) {
    body.push_back({8, 9});
    body.push_back({9, 9});
    body.push_back({10, 9});
    body.push_back({11, 9});
    this->direction = LEFT;
    this->crashed = false;
    this->segmentSize = segmentSize;
    this->boardSizeWidth = boardSizeW;
    this->boardSizeHeight = boardSizeH;
    this->speedBoost = false; // speedBoost variable set to false
    this->betterAppleBoost = false; // betterAppleBoost variable set to false
    this->godModeBoost = false; // godModeBoost variable set to false 
}

Snake::~Snake() {
    // TODO Auto-generated destructor stub
}

void Snake::update() {
    vector<int> oldHead = this->getHead();

    switch(this->direction) {
        case LEFT: {
            this->body[0][0] -= 1;
            break;
        }
        case DOWN: {
            this->body[0][1] += 1;
            break;
        }
        case RIGHT: {
            this->body[0][0] += 1;
            break;
        }
        case UP: {
            this->body[0][1] -= 1;      
            break;
        }
        case NONE: {
            break;
        }
    }

    if(oldHead[0] == -1 || oldHead[0] == boardSizeWidth || oldHead[1] == -1 || oldHead[1] == boardSizeHeight) {
        crashed = true;
        return;
    }

    int prevX = oldHead[0];
    int prevY = oldHead[1];
    for (unsigned int i = 1; i < this->body.size(); i++) {
        int currX = this->body[i][0];
        int currY = this->body[i][1];
        this->body[i][0] = prevX;
        this->body[i][1] = prevY;
        prevX = currX;
        prevY = currY;
    }

    checkSelfCrash();
}

void Snake::draw() {

    /* change color of snake when boosts are active, this wasnt neccesary but i misunderstood 
    the first boost spec and made the snake change to purple initially, ima just leave it, 
    now it changes to green for speedBoost, orange for betterAppleBoost and gray for godMode :) */
    
    if (speedBoost) { 
        int headX = this->body[0][0];
        int headY = this->body[0][1];
        ofSetColor(ofColor::deepPink);
        ofDrawRectangle(headX * segmentSize, headY * segmentSize, segmentSize, segmentSize);

        for (unsigned int i = 1; i < body.size(); i++) { // modified loop to start at position 1, since '0' is the head
            int curX = this->body[i][0];
            int curY = this->body[i][1];
            ofSetColor(ofColor::lightPink); // Changed the snake color 
            ofDrawRectangle(curX * segmentSize, curY * segmentSize, segmentSize, segmentSize);
        }
    } else if (betterAppleBoost) {
        // changing the head color
        int headX = this->body[0][0];
        int headY = this->body[0][1];
        ofSetColor(ofColor::forestGreen);
        ofDrawRectangle(headX * segmentSize, headY * segmentSize, segmentSize, segmentSize);

        for (unsigned int i = 1; i < body.size(); i++) { // modified loop to start at position 1, since '0' is the head
            int curX = this->body[i][0];
            int curY = this->body[i][1];
            ofSetColor(ofColor::lightGreen); // Changed the snake color 
            ofDrawRectangle(curX * segmentSize, curY * segmentSize, segmentSize, segmentSize);
        }
    } else if (godModeBoost) {
         // changing the head color
         int headX = this->body[0][0];
         int headY = this->body[0][1];
         ofSetColor(ofColor::darkGray);
         ofDrawRectangle(headX * segmentSize, headY * segmentSize, segmentSize, segmentSize);
 
         for (unsigned int i = 1; i < body.size(); i++) { // modified loop to start at position 1, since '0' is the head
             int curX = this->body[i][0];
             int curY = this->body[i][1];
             ofSetColor(ofColor::lightGray); // Changed the snake color 
             ofDrawRectangle(curX * segmentSize, curY * segmentSize, segmentSize, segmentSize);
        }
    } else { 
        int headX = this->body[0][0];
        int headY = this->body[0][1];
        ofSetColor(ofColor::darkBlue);
        ofDrawRectangle(headX * segmentSize, headY * segmentSize, segmentSize, segmentSize);

        for (unsigned int i = 1; i < body.size(); i++) { // modified loop to start at position 1, since '0' is the head
            int curX = this->body[i][0];
            int curY = this->body[i][1];
            ofSetColor(ofColor::lightBlue); // Changed the snake color 
            ofDrawRectangle(curX * segmentSize, curY * segmentSize, segmentSize, segmentSize);
        }
    }   
}

void Snake::changeDirection(Direction d) {

    if(this->direction == LEFT and d == RIGHT)
        return;
    if(this->direction == RIGHT and d == LEFT) 
        return;
    if(this->direction == UP and d == DOWN) 
        return;
    if(this->direction == DOWN and d == UP)
        return;
    
    this->direction = d;
}

void Snake::checkSelfCrash() {
    std::vector<std::vector<int>> snake = this->body;
    vector<int> head = snake[0];
    for(unsigned int i = 1; i < snake.size(); i++) { 
        if (!this->getGodModeBoost()) { // logic to keep snake alive when godModeBoost is active
            if(head[0] == snake[i][0] and head[1] == snake[i][1]) {
                crashed = true;
                return;
            }
        } else {
            if(head[0] == snake[i][0] and head[1] == snake[i][1]) {
                crashed = false;
                return;
            }
        }
        
    }
}

void Snake::grow() {
    vector<int> newSegment = this->getTail();
    this->body.push_back(newSegment);
}

void Snake::shrink() {
    this->body.pop_back(); //deletes the last segment of the body, called in the gamestate.cpp key pressed method
}