#pragma once
#include <vector>

class Entity {

protected: 
    
public: 

    // Getters and Setters
    
    virtual int getXposition() = 0;
    virtual int getYposition() = 0;
  

    // Draw function

    virtual void drawEntity() = 0;


};