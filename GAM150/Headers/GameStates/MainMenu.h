#pragma once

#ifndef MAINMENU_HEADER
#define MAINMENU_HEADER

//Includes
#include "StateManager.h"
#include "Assets.h"
#include "UI.h"

extern int current, previous, next;

void loadMainMenu();
void initMainMenu();
void updateMainMenu();
void drawMainMenu();
void freeMainMenu();
void unloadMainMenu();

#endif