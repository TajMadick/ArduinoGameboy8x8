#include "Menu.h"

Menu::Menu(Interfaces taskInterfaces, IO io): 
  TaskGroup(taskInterfaces, TG_TPYE::MENU), io(io)
{
  addChild({0, renderScreenWrapper, this});
  addChild({0, listenToJoystickWrapper, this});
  addChild({0, listenToButtonWrapper, this});
  currentMusic = io.musicPlayer->GetCurrentSongIndex();
}

Menu::~Menu()
{
  DEBUG_PRINTLN("DestructMenu");
  clearChildren();
}

bool Menu::isSomethingOnTileWrapper(Coords tile, void* object)
{
  return static_cast<Menu*>(object)->isSomethingOnTile(tile);
}

bool Menu::isSomethingOnTile(Coords tile) 
{
  switch (currentSettingsRow)
  {
  case 0:
    if (displayMatrixForRow != currentSettingsRow || displayMatrixForCol != currentMusic)
    {
      if (currentMusic == -2)
      {
        memcpy_P(displayMatrix, mute, 8);
      }
      if (currentMusic == -1)
      {
        memcpy_P(displayMatrix, play, 8);
      }
      if (currentMusic == 0)
      {
        memcpy_P(displayMatrix, shuffle, 8);
      }
      if (currentMusic > 0)
      {
        // linke Ziffer in Buffer
        memcpy_P(displayMatrix, numbers[(currentMusic / 10)], 8);
        
        byte rightNumber = currentMusic % 10;

        for (int i = 0; i < 8; i++)
        {
          // Zeile i linker Ziffer um 4 nach links verschieben
          displayMatrix[i] = displayMatrix[i] << 4;
          // rechte Ziffer Zeile i aus Speicher holen
          byte rightDigit_i = pgm_read_byte_near(&numbers[rightNumber][i]);
          // Sicherheitshalber linken 4 Bits 0 setzen (sind normal eh schon 0)
          rightDigit_i &= 0x0F;
          // Zusammenfügen
          displayMatrix[i] |= rightDigit_i;
        }
      }

      displayMatrixForRow = 0;
      displayMatrixForCol = currentMusic;
    }

    return getPixel(displayMatrix, tile);
    
  case 1:
    if (displayMatrixForRow != currentSettingsRow || displayMatrixForCol != currentDifficulty)
    {
      memcpy_P(displayMatrix, &difficulties[currentDifficulty], 8);
      displayMatrixForRow = 1;
      displayMatrixForCol = currentDifficulty;
    }

    return getPixel(displayMatrix, tile);
   
  case 2:
    if (displayMatrixForRow != currentSettingsRow || displayMatrixForCol != currentGame)
    {
      displayMatrixForRow = 2;
      displayMatrixForCol = currentGame;
      currentFrame = 0;
      lastAnimationUpdate = 0;
    }

    if (currentGame == 0 && lastAnimationUpdate + MENU_SNAKE_ANIMATION_DELAY <= millis())
    {
      memcpy_P(displayMatrix, &snakeMenuAnimation[currentFrame], 8);
      lastAnimationUpdate = millis();
      currentFrame = (currentFrame + 1) % (sizeof(snakeMenuAnimation)/8);
    }
    else if (currentGame == 1 && lastAnimationUpdate + MENU_PONG_ANIMATION_DELAY <= millis())
    {
      memcpy_P(displayMatrix, &pongMenuAnimation[currentFrame], 8);
      lastAnimationUpdate = millis();
      currentFrame = (currentFrame + 1) % (sizeof(pongMenuAnimation)/8);
    }

    return getPixel(displayMatrix, tile);
    
  default:
    break;
  }

  return false;
} 

bool Menu::getPixel(byte matrix[8], Coords tile)
{
  // 7 - tile.col, da das 7. Bit eigentlich die 0. col ist
  return matrix[tile.row] & (1 << (7 - tile.col));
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

  if (newDir == NONE) return;
  if (!io.joystick->joystickAllowed(MENU_JOYSTICK_DELAY)) return;

  if (newDir == UP && currentSettingsRow > 0) currentSettingsRow--;
  else if (newDir == DOWN && currentSettingsRow + 1 < MENU_ROWS) currentSettingsRow++;
  else if (newDir == LEFT && currentSettingsRow == 0 && currentMusic > MENU_MIN_COL_MUSIC) currentMusic--;
  else if (newDir == LEFT && currentSettingsRow == 1 && currentDifficulty > 0) currentDifficulty--;
  else if (newDir == LEFT && currentSettingsRow == 2 && currentGame > 0) currentGame--;
  else if (newDir == RIGHT && currentSettingsRow == 0 && currentMusic < MENU_MAX_COL_MUSIC) currentMusic++;
  else if (newDir == RIGHT && currentSettingsRow == 1 && currentDifficulty + 1 < MENU_DIFFICULTIES) currentDifficulty++;
  else if (newDir == RIGHT && currentSettingsRow == 2 && currentGame + 1 < MENU_GAMES) currentGame++;

  io.joystick->setJoystick();
}

int Menu::listenToButtonWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Menu*>(object)->listenToButton(ctx);
  return -1;
}

void Menu::listenToButton(TaskInterface& ctx)
{
  if (!io.joystick->joystickButtonAllowed(JOYSTICK_BUTTON_DELAY)) return;
  //if (!io.button->buttonAllowed(JOYSTICK_BUTTON_DELAY)) return;

  /*
  if (io.button->isPressed()) 
  {
    io.button->setButton();
  */

  if (io.joystick->isPressed()) 
  {
    io.joystick->setJoystickButton();
    if (currentSettingsRow == 0) io.musicPlayer->LoadRecord(currentMusic);
    else if (currentSettingsRow == 2) 
    {
      switch (currentGame)
      {
      case 0:
        ctx.changeProgram(SNAKE, currentDifficulty);
        break;
      case 1:
        ctx.changeProgram(PONG, currentDifficulty);
        break;
      default:
        break;
      }
    }
  }
}