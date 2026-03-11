#pragma once
#pragma once

#ifndef SPLASHSCREEN_HEADER
#define SPLASHSCREEN_HEADER

//Includes
#include "StateManager.h"
#include "Assets.h"
#include "UI.h"

extern int current, previous, next;

void loadSplashScreen();
void initSplashScreen();
void updateSplashScreen();
void drawSplashScreen();
void freeSplashScreen();
void unloadSplashScreen();

#endif