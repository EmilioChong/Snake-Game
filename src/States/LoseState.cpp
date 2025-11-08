#include "LoseState.h"

LoseState::LoseState() {

}

LoseState::~LoseState() {
    
}


void LoseState::reset() {

    setFinished(false);
    setNextState("");
    return;

}

void LoseState::update() {

}

void LoseState::draw() {
    ofSetColor(ofColor::black);
    ofDrawRectangle(0,0,ofGetWidth(),ofGetHeight());
    ofSetColor(ofColor::white);
    string text = "You lost! Press m to return to the menu or press ESC to exit.";
    string text2 = "Your final score is: " + to_string(getFinalScore());
    ofDrawBitmapString(text, ofGetWidth()/2-8*text.length()/2, ofGetHeight()/2-11);
    ofDrawBitmapString(text2, ofGetWidth()/2-8*text2.length()/2, ofGetHeight()/2+2);
    return;
}

void LoseState::keyPressed(int key) {

    if(key == 'm' || key == 'M') {
        setNextState("MenuState");
        setFinished(true);
        return;
    }
}