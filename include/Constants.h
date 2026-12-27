#pragma once

#include "Songs.h"

#define BUZZER_PIN                  11

#define BUTTON_PIN                  7

#define JOYSTICK_X_PIN              0
#define JOYSTICK_Y_PIN              1
#define JOYSTICK_CLICK_PIN          2
#define JOYSTICK_DIFF               100
#define JOYSTICK_BUTTON_DELAY       300

#define DIN_PIN                     13
#define CLK_PIN                     8
#define CS_PIN                      12

#define EMPTY_ANALOG                5

#define MAX_TASK_CHILDREN_TASKS     5
#define MAX_TASKS                   10

#define SCREEN_BLINKING_INTERVAL    250

#define SNAKE_MOVING_INTERVAL_EASY  600
#define SNAKE_MOVING_INTERVAL_MID   400
#define SNAKE_MOVING_INTERVAL_HARD  250
#define SNAKE_MOVING_INTERVAL_MAX   150

#define PONG_MOVING_INTERVAL_EASY   600
#define PONG_MOVING_INTERVAL_MID    400
#define PONG_MOVING_INTERVAL_HARD   250
#define PONG_MOVING_INTERVAL_MAX    150
#define PONG_BALL_INTERVAL_EASY     600
#define PONG_BALL_INTERVAL_MID      400
#define PONG_BALL_INTERVAL_HARD     250
#define PONG_BALL_INTERVAL_MAX      150

#define BUZZER_WARNING_FREQUENCY    100
#define BUZZER_WARNING_DURATION     400

#define BUZZER_SUCCESS_FREQUENCY    900
#define BUZZER_SUCCESS_DURATION     100

#define MENU_ROWS                   3
#define MENU_MIN_COL_MUSIC          -2
#define MENU_MAX_COL_MUSIC          allSongsCount
#define MENU_GAMES                  2
#define MENU_DIFFICULTIES           4
#define MENU_JOYSTICK_DELAY         300
#define MENU_SNAKE_ANIMATION_DELAY  400
#define MENU_PONG_ANIMATION_DELAY  400

#define MUSICPLAYER_DELAY_CHANGE    100
#define MUSICPLAYER_CUTOFF_RESUME   100