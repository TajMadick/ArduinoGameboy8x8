#pragma once

#include <Arduino.h>

class TaskInterface; // nur ankündigen ... nicht includen sonst circualr
class Task;
class Screen;
class Buzzer;
class Button;
class Joystick;
class SoundEffectPlayer;
class MusicPlayer;

enum DIRECTION {
    UP,
    LEFT,
    RIGHT,
    DOWN,
    NONE
};

enum GAME_STATE {
    NOT_PLAYING,
    PLAYING
};

enum MUSIK_PLAYER_STATE {
    RECORD_LOADED,
    EMPTY,
    SHUFFLE,
    PLAYLIST
};

enum PROGRAM {
    MENU = 0,
    SNAKE = 1,
    PONG = 2,
};

enum BuzzerPriority {
    None = 0,
    Music = 1,
    Sound = 2,
};
struct Coords {
    int row;
    int col;

    bool operator==(const Coords& other) const 
    {
        return (this->row == other.row) && (this->col == other.col);
    }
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

struct Interfaces {
  Task* (*addTask)(
    byte parentId, 
    NewTaskParameters params
  );
  Task* (*addRootTask)(
    NewTaskParameters params
  );
  bool (*deleteTask)(
    byte id
  );
  void (*changeProgram)(
    PROGRAM newProgram, int difficulty
  );
};

struct IO {
    Screen* screen;
    Joystick* joystick;
    Buzzer* buzzer;
    Button* button;
    SoundEffectPlayer* soundEffectPlayer;
    MusicPlayer* musicPlayer;
};  