#pragma once 
#include <vector>
#include "StaticEntity.h"

class Obstacle : public StaticEntity {

public:

int cellSize = 25;
int boardSizeWidth = 64, boardSizeHeight = 36;
void drawEntity();

Obstacle(int x, int y): StaticEntity(x, y) {

}

};
