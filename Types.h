#pragma once

#include <Arduino.h>

enum DIRECTION {
    UP,
    LEFT,
    RIGHT,
    DOWN,
    NONE
};

struct Coords {
    int row;
    int col;
};