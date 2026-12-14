#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Snake.h"
#include "Menu.h"

union Program
{
  Menu menu;
  Snake snake;
  
  // beim erstellen kein Objekt konstruieren
  Program() {}
  ~Program() {}
};