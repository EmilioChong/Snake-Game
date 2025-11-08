#include "GameState.h"
#include "Snake.h"

//--------------------------------------------------------------
GameState::GameState() {
    foodSpawned = false;
    appleSpawnTime = 0; // setting appleSpawnTime to zero
    cellSize = 25;
    boardSizeWidth = 64;
    boardSizeHeight = 36;
    snake = new Snake(cellSize, boardSizeWidth, boardSizeHeight); 
    music.load("default_music.mp3"); //defines music as the sound we need


    // Added more obstacles 
    
    obstacles.push_back(Obstacle(5, 14));
    obstacles.push_back(Obstacle(13, 18));
    obstacles.push_back(Obstacle(32, 22));
    
    obstacles.push_back(Obstacle(25, 32));
    obstacles.push_back(Obstacle(40, 30));

    
    obstacles.push_back(Obstacle(42, 9));
    obstacles.push_back(Obstacle(51, 24));   /*creates an obstacle instance, push back more objects 
                                            in the adjacent spots to create shapes */
    obstacles.push_back(Obstacle(57, 6));

}
//--------------------------------------------------------------
GameState::~GameState() {
    delete snake;
}
//--------------------------------------------------------------
void GameState::reset() {
    delete snake;
    snake = new Snake(cellSize, boardSizeWidth, boardSizeHeight);
    foodSpawned = false;
    setFinished(false);
    setNextState("");
    snake->setScore(0);

    boostStartTime = 0; // just in case

}
//--------------------------------------------------------------

// helper for recursive function receives an index
bool checkObstacleCrashHelper(vector<Obstacle> obstacles, Snake* snake, unsigned int i) {
    
    // Base case
    if (i >= obstacles.size()) {
        return false; 
    }

    std::vector<std::vector<int>> snakeBody = snake->getBody(); // body 
    vector<int> head = snakeBody[0]; // head 

    if (!snake->getGodModeBoost()) { // keeps snake alive when godBoost is active
        if (head[0] == obstacles[i].getXposition() && head[1] == obstacles[i].getYposition()) {
            return true; 
        }
    }

    return checkObstacleCrashHelper(obstacles, snake, i + 1); // Recursive call to check the next obstacle
}


// main function, calls helper 
bool GameState::checkObstacleCrash(vector<Obstacle> obstacles, Snake* snake) {
    return checkObstacleCrashHelper(obstacles, snake, 0);
}

void GameState::update() {


    //music.setPaused(false); //if entered into the pause state, it will first check if the music is paused and will resume it

    if(!music.isPlaying()) { //when gamestate begins, it will check if the music is playing, play it if its not
        music.play();
    }

    if(snake->isCrashed() || checkObstacleCrash(obstacles, snake)) { // checkObstacleCrash(obstacles, snake)
        this->setNextState("LoseState");
        this->setFinished(true);
        music.stop(); //stops the music when the game is over
        return;
    }

    /* i know this is repetitive but esta doble porque if you put it to startTime and setboost == true
    when the score hits 50, it activates the speed boost before eating the purple apple and we don't want that */
    if (snake->getScore() != 50 && snake->getScore() != 100 && snake->getScore() != 150) {
        if(snake->getHead()[0] == currentFoodX && snake->getHead()[1] == currentFoodY) {

            if (snake->getBetterAppleBoost()) { // if the betterAppleBoost is active it grows by two cells
                snake->grow();
                snake->grow();
            } else { 
                snake->grow();
            }
            foodSpawned = false;
            snake->updateScore(10);       
        }   
    } else if (snake->getScore() == 50) {
        if(snake->getHead()[0] == currentFoodX && snake->getHead()[1] == currentFoodY) {
            boostStartTime = ofGetElapsedTimef(); //setting speed Boost start time after eating the purple apple
            snake->setSpeedBoost(true); 
    
            snake->grow();
            foodSpawned = false;
            snake->updateScore(10);
        }
    } else if (snake->getScore() == 100) {
        if(snake->getHead()[0] == currentFoodX && snake->getHead()[1] == currentFoodY) {
            boostStartTime = ofGetElapsedTimef(); // setting betterAppleBoost start time after eating the green apple
            snake->setBetterAppleBoost(true);

            if (snake->getBetterAppleBoost()) { // when the betterApple 'green apple' is eaten it grows by two cells
                snake->grow();
                snake->grow();
            } else {
                snake->grow();
            }
            foodSpawned = false;
            snake->updateScore(10); 
        }
    } else if (snake->getScore() == 150) {
        if(snake->getHead()[0] == currentFoodX && snake->getHead()[1] == currentFoodY) {
            boostStartTime = ofGetElapsedTimef(); // setting betterAppleBoost start time after eating the green apple
            snake->setGodModeBoost(true);

            if (snake->getBetterAppleBoost()) { // when the betterApple 'green apple' is eaten it grows by two cells
                snake->grow();
                snake->grow();
            } else {
                snake->grow();
            }
            foodSpawned = false;
            snake->updateScore(10);
        }
    }

    if (snake->getSpeedBoost() && (ofGetElapsedTimef() - boostStartTime >= boostDuration)) {
        snake->setSpeedBoost(false); // stops power up after 15 seconds 
    }

    if (snake->getBetterAppleBoost() && (ofGetElapsedTimef() - boostStartTime >= boostDuration)) {
        snake->setBetterAppleBoost(false); // stops power up after 15 seconds 
    }

    if (snake->getGodModeBoost() && (ofGetElapsedTimef() - boostStartTime >= boostDuration)) {
        snake->setGodModeBoost(false); // stops power up after 15 seconds 
    }

    // this makes the snake go quicker when the speedBoost is active, when it isn't it goes normal speed 
    if (snake->getSpeedBoost() && ofGetFrameNum() % 6 == 0) { 
        snake->update();
    } else if (!snake->getSpeedBoost() && ofGetFrameNum() % 10 == 0) {
        snake->update();
    }

    foodSpawner(); 
    intercepted(); //added intercepted to update, it will check if the position of the food is valid
}    
//--------------------------------------------------------------
void GameState::draw() {
    drawBoardGrid();
    snake->draw();
    drawFood();

    for(size_t i = 0; i < obstacles.size(); i++) {
        obstacles[i].drawEntity(); //goes back to the obstacle.cpp to draw the obstacle (can add more functions to call to make specific shapes)
    }
}
//--------------------------------------------------------------
void GameState::keyPressed(int key) { //place to add the debug keys

    if(key == 'e' || key == 'E'){
        foodSpawned = false;
    }

    if(key == 'a' || key == 'A') {
        snake->updateScore(10); 
    } //updates the score 

    if(key == 'u' || key == 'U') {
        if(snake->getBody().size() > 2){
            snake->shrink(); // calls shrink to shorten the body vector and make the snake smaller  
        }  
    }

    // if(key == 'p' || key == 'P') {
    //     this->setNextState("PauseState");
    //     this->setFinished(true);
    //     music.setPaused(true);
    // }
    
    if(key != OF_KEY_LEFT && key != OF_KEY_RIGHT && key != OF_KEY_UP && key != OF_KEY_DOWN) { return; }

    switch(key) {
        case OF_KEY_LEFT:
            snake->changeDirection(LEFT);
            break;
        case OF_KEY_RIGHT:
            snake->changeDirection(RIGHT);
            break;
        case OF_KEY_UP:
            snake->changeDirection(UP);
            break;
        case OF_KEY_DOWN:
            snake->changeDirection(DOWN);
            break;
    }
}
//--------------------------------------------------------------
void GameState::foodSpawner() {
    //make sure the food positions and obstacle positions have not intercepted.
    if(!foodSpawned) {
        appleSpawnTime = ofGetElapsedTimef(); // sets the time to when the food is spawned
        bool isInSnakeBody;
        do { //this checks if there is a valid position
            isInSnakeBody = false;
            currentFoodX = ofRandom(1, boardSizeWidth-1);
            currentFoodY = ofRandom(1, boardSizeHeight-1);
            for(unsigned int i = 0; i < snake->getBody().size(); i++) {
                if(currentFoodX == snake->getBody()[i][0] and currentFoodY == snake->getBody()[i][1]) {
                    isInSnakeBody = true;
                }
            }
        } while(isInSnakeBody); 
        foodSpawned = true;
    }
}
//--------------------------------------------------------------
void GameState::drawFood() { //check for the power up food, might have to tweak to make the apple green

    //make sure the food positions and obstacle positions have not intercepted
    if (snake->getScore() == 50) { // makes the apple purple for speedBoost 
        ofSetColor(ofColor::purple);
    } else if (snake->getScore() == 100) { // makes the apple green for betterAppleBoost
        ofSetColor(ofColor::green);
    } else if (snake->getScore() == 150) {
        ofSetColor(ofColor::whiteSmoke); // makes the white apple for godModeBoost 
    } else {
        if (foodSpawned) {
            float timePassedSinceSpawned = ofGetElapsedTimef() - appleSpawnTime; // if theres food spawed this is the time since it spawed
    
            // logic to switch through colors 
            if (timePassedSinceSpawned < 10) {
                ofSetColor(ofColor::red);
            } else if (timePassedSinceSpawned < 20) {
                ofSetColor(ofColor::darkOrange);
            } else if (timePassedSinceSpawned < 30) {
                ofSetColor(ofColor(139, 69, 19)); // brown color, since "ofColor::brown" just make the apple red for some reason
            } else {
                foodSpawned = false;
                appleSpawnTime = ofGetElapsedTimef(); // sets the appleSpawn again to elapsedTime
                return; 
            }
        }
    }  
    
    ofDrawRectangle(currentFoodX*cellSize, currentFoodY*cellSize, cellSize, cellSize);

}

//--------------------------------------------------------------
void GameState::drawStartScreen() {
    ofSetColor(ofColor::black);
    ofDrawRectangle(0,0,ofGetWidth(),ofGetHeight());
    ofSetColor(ofColor::white);
    string text = "Press any arrow key to start.";
    ofDrawBitmapString(text, ofGetWidth()/2-8*text.length()/2, ofGetHeight()/2-11);
    return;
}
//--------------------------------------------------------------
void GameState::drawLostScreen() {
    ofSetColor(ofColor::black);
    ofDrawRectangle(0,0,ofGetWidth(),ofGetHeight());
    ofSetColor(ofColor::white);
    string text = "You lost! Press any arrow key to play again";
    string text2 = "or press ESC to exit.";
    ofDrawBitmapString(text, ofGetWidth()/2-8*text.length()/2, ofGetHeight()/2-11);
    ofDrawBitmapString(text2, ofGetWidth()/2-8*text2.length()/2, ofGetHeight()/2+2);
    return;
}
//--------------------------------------------------------------
void GameState::drawBoardGrid() {

    ofDrawGrid(25, 64, false, false, false, true);
    
    // ofSetColor(ofColor::white);
    // for(int i = 0; i <= boardSize; i++) {
    //     ofDrawLine(i*cellSize, 0, i*cellSize, ofGetHeight());
    //     ofDrawLine(0, i*cellSize, ofGetWidth(), i*cellSize);
    // }

    ofSetColor(ofColor::white); //sets the score text color
    string text = "Score: " + to_string(snake->getScore()); //creates a string of the score 
    ofDrawBitmapString(text, ofGetWidth()/2-8*text.length()/2, ofGetHeight()/2-500); //adjusts where the score will appear


    /* I know the spec said to make it a count until 15, but that doesn't make much sense, made it a count 
    down since it seems more appropriate for a game */
    
    if (snake->getBetterAppleBoost() || snake->getGodModeBoost() || snake->getSpeedBoost()) { // if any boost is active we'll print the time remaining
        float timeRemaining = boostDuration - (ofGetElapsedTimef() - boostStartTime);

        string timerText = "Boost TimeLeft: " + to_string((int)timeRemaining) + "s"; // type cast timeRemining to int, because if not you have all the decimals
        ofDrawBitmapString(timerText, ofGetWidth()/2 - 8 * timerText.length()/2, ofGetHeight()/2 - 480); // printing it under the score

    }

    return;
}
//--------------------------------------------------------------

void GameState::intercepted() {
    
    for(size_t i = 0; i < obstacles.size(); i++) {

        if(currentFoodX == obstacles[i].getXposition() && currentFoodY == obstacles[i].getYposition()) {
            foodSpawned = false;
        }
    }
} 
