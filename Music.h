#pragma once

#include <Arduino.h>
#include "Songs.h"

class Music
{
  public:
    int songCount = songCount;

    Music();
    void PlaySong(int songIndex, int buzzerPin);
};