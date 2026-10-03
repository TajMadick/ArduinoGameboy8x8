#pragma once

#include <Arduino.h>

class TaskInterface; // nur ankündigen ... nicht includen sonst circualr
class Screen;
class Buzzer;
class Joystick;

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
    int interval;
    int (*callback)(TaskInterface& ctx, void* object);
    void* object;
    bool oneTime;

    NewTaskParameters(
        int interval,
        int (*callback)(TaskInterface& ctx, void* object),
        void* object,
        bool oneTime = false
    ): interval(interval), callback(callback), 
    object(object), oneTime(oneTime)
    {}
};

enum SNAKE_GAME_STATE {
    DEAD,
    PLAYING
};

struct IO {
    Screen* screen;
    Joystick* joystick;
    Buzzer* buzzer;
};  