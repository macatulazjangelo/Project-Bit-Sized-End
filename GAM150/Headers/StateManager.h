#pragma once
#ifndef STATEMANAGER_HEADER
#define STATEMANAGER_HEADER
#include "SplashScreen.h"
#include "MainMenu.h"
#include "Level1.h"

enum gameStates{ 
	gsCombat = -1, 
	gsQuit = 0, 
	gsSplashScreen,
	gsMainMenu, 
	gsLevel1, 
	gsLevel2,
	gsLevel3,
	gsRestart};
using gsFNPTR = void(*)();
extern gsFNPTR gsLoad, gsInit, gsUpdate, gsDraw, gsFree, gsUnload;
extern int current, previous, next;


/*!*****************************************************************************
Initialize the state manager with specified state.

@param [in] startingState
The game state the game will begin on

@return void
*******************************************************************************/
void initializeStateManager(int startingState);
/*!*****************************************************************************
Update the gs function pointers to point to the specified game state's functions. 
Note: If a new game state is added to the game, please add a switch case to the function definition

@return void
*******************************************************************************/
void updateStateManager();


#endif // !STATEMANAGER_HEADER


