#include "Menu.h"

Menu::Menu(TaskInterface ctx, IO io): 
  io(io), ctx(ctx)
{
  ctx.addChild({0, renderScreenWrapper, this});
  ctx.addChild({0, listenToJoystickWrapper, this});
}

Menu::~Menu()
{
  clearChildren();
}

bool Menu::isSomethingOnTileWrapper(Coords tile, void* object)
{
  return static_cast<Menu*>(object)->isSomethingOnTile(tile);
}

bool Menu::isSomethingOnTile(Coords tile) 
{
  switch (currentSettingsCol)
  {
  case 0:
    switch (currentMusic)
    {
    case -1:
      return getPixel((byte*)pgm_read_word_near(play), tile);
    case 0:
      return getPixel((byte*)pgm_read_word_near(shuffle), tile);
    default:
      break;
    }
    break;
    
  case 1:
    return false;
    break;
   
  case 2:
    return false;
    break;
 
  default:
    break;
  }

  return false;
} 

bool Menu::getPixel(byte matrix[8], Coords tile)
{
  // 7 - tile.col, da das 7. Bit eigentlich die 0. col ist
  return matrix[tile.row] && (1 << 7 - tile.col);
}

int Menu::renderScreenWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Menu*>(object)->renderScreen();
  return -1;
}

void Menu::renderScreen()
{
  io.screen->drawScreen(isSomethingOnTileWrapper, this);
}

int Menu::listenToJoystickWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Menu*>(object)->listenToJoystick();
  return -1;
}

void Menu::listenToJoystick()
{
  DIRECTION newDir = io.joystick->getDir();
  if (newDir == UP && currentSettingsCol > 0) currentSettingsCol--;
  else if (newDir == DOWN && currentSettingsCol + 1 < MENU_ROWS) currentSettingsCol++;
  else if (newDir == LEFT && currentSettingsCol == 0 && currentMusic > MENU_MIN_COL_MUSIC) currentMusic--;
  else if (newDir == LEFT && currentSettingsCol == 1 && currentGame > 0) currentGame--;
  else if (newDir == LEFT && currentSettingsCol == 2 && currentDifficulty > 0) currentDifficulty--;
  else if (newDir == RIGHT && currentSettingsCol == 0 && currentMusic < MENU_MAX_COL_MUSIC) currentMusic++;
  else if (newDir == RIGHT && currentSettingsCol == 1 && currentGame + 1 < MENU_GAMES) currentGame++;
  else if (newDir == RIGHT && currentSettingsCol == 2 && currentDifficulty + 1 < MENU_DIFFICULTIES) currentDifficulty;
  else io.soundEffectPlayer->warningSound();
}