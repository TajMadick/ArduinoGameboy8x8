#pragma once

#include <Arduino.h>

class TaskInterface; // nur ankündigen ... nicht includen sonst circualr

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

struct NewTaskParameters {
    unsigned long interval;
    int (*callback)(TaskInterface& ctx);
    bool oneTime = false;
};