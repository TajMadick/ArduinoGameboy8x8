#pragma once

#include <Arduino.h>
#include "Snake.h"

union Program
{
  Snake snake;

  // beim erstellen kein Objekt konstruieren
  Program() {}
  ~Program() {}
};