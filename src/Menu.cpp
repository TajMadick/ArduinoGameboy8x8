#include "Menu.h"

Menu::Menu(TaskInterface ctx, IO io): 
  io(io), ctx(ctx)
{
  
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
  return false;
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