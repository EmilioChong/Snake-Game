#pragma once 
#include <vector> 
#include "Entity.h"

class StaticEntity : public Entity {
protected:
    int xPosition; 
    int yPosition; 

public:

    // Constructor
    StaticEntity(int x, int y) {
        this->xPosition = x;
        this->yPosition = y;
    }

    // Getters 
    int getXposition() { return xPosition; }
    int getYposition() { return yPosition; }

    // Pure virtual drawing function, overriden in the obstacles class
    virtual void drawEntity() = 0; 

};