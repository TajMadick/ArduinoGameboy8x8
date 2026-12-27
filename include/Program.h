#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Snake.h"
#include "Pong.h"
#include "Menu.h"

union Program
{
  Menu menu;
  Snake snake;
  Pong pong;
  
  // beim erstellen kein Objekt konstruieren
  Program() {}
  ~Program() {}
};