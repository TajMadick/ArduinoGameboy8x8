#pragma once

#include <Arduino.h>

// Hier zentral für das GESAMTE Projekt alles (2) nur error (1) oder ausschalten (0):
#define DEBUG 1

#if DEBUG == 2
  #define DEBUG_BEGIN(x)      Serial.begin(x)
  #define DEBUG_PRINT(...)    Serial.print(__VA_ARGS__)
  #define DEBUG_PRINTLN(...)  Serial.println(__VA_ARGS__)
  #define DEBUG_PRINT(...)    Serial.print(__VA_ARGS__)
  #define DEBUG_PRINTLN(...)  Serial.println(__VA_ARGS__)
#elif DEBUG == 1
  #define DEBUG_BEGIN(x)      Serial.begin(x)
  #define DEBUG_PRINT(...)
  #define DEBUG_PRINTLN(...)
  #define ERROR_PRINT(...)    Serial.print(__VA_ARGS__)
  #define ERROR_PRINTLN(...)  Serial.println(__VA_ARGS__)
#else
  #define DEBUG_BEGIN(x)
  #define DEBUG_PRINT(...)
  #define DEBUG_PRINTLN(...)
  #define ERROR_PRINT(...) 
  #define ERROR_PRINTLN(...)
#endif