#include "Obstacle.h"
#include "ofMain.h"

void Obstacle::drawEntity() {
    
    
    ofSetColor(ofColor::gray);
    ofDrawRectangle(xPosition*cellSize, yPosition*cellSize, cellSize, cellSize);
} //is called from gameState.cpp, it will create the objbects of the vector seeperately, can change color
