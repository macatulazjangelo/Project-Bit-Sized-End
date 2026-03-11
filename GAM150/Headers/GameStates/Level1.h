#pragma once

#ifndef LEVEL1_HEADER
#define LEVEL1_HEADER

//Includes
#include "Map.h"
#include "StateManager.h"
#include "Player.h"
#include "Combat.h"
#include "Assets.h"
#include "Objects.h"
#include "Card.h"
#include "UI.h"

extern GridPos arenaStartPos;
extern int current, previous, next;
extern int enemyCounter;

void loadLevel1();
void initLevel1();
void updateLevel1();
void drawLevel1();
void freeLevel1();
void unloadLevel1();



////////////////////////
//DEPRECATED
/*!*****************************************************************************
Dynamically allocate memory for a Level that is the combat arena. 
Initialize the level. 
Initialize combat phase. 
Note: Will be moved to Combat.cpp in future
@return void
*******************************************************************************/
void createCombatArena();

/*!*****************************************************************************
Free the memory used by the combat arena Level

@return void
*******************************************************************************/
void freeCombatArena();









#endif // !LEVEL1_HEADER

