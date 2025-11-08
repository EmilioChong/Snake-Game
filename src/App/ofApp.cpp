#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){

    ofSetWindowTitle("Snake");

    gameState = new GameState();
    menuState = new MenuState();
    loseState = new LoseState();
    pauseState = new PauseState();
    currentState = menuState;

}

//--------------------------------------------------------------
void ofApp::update(){
    if(currentState->hasFinished()) {

        if(currentState->getNextState() == "GameState") {
            
            if(currentState != pauseState){
                gameState->reset();
            }
            
            currentState = gameState;

        } else if(currentState->getNextState() == "MenuState") {
        
            menuState->reset();
            currentState = menuState;

        } else if(currentState->getNextState() == "LoseState") { 
          
            loseState->reset();
            loseState->setFinalScore(gameState->snake->getScore()); //passes the score to the lose state, it will be displayed there
            currentState = loseState; 

        } else if(currentState->getNextState() == "PauseState") {
            
            currentState = pauseState;
        
        }
        currentState->setFinished(false);
    }
    currentState->update();
}

//--------------------------------------------------------------
void ofApp::draw(){
    currentState->draw();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
    //handle the pause state here checking current state when needed 

    currentState->keyPressed(key);
    
        if((key == 'p' || key == 'P') && !currentState->hasFinished()) {

        if(currentState == pauseState) {
            currentState->setNextState("GameState");
        }
    
        else if(currentState == gameState) {
            currentState->setNextState("PauseState");
        }

        currentState->setFinished(true);
        return;
    }
}
//--------------------------------------------------------------