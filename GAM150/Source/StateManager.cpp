#include "StateManager.h"
#include <iostream>


int current = 0, previous = 0, next = 0;

gsFNPTR gsLoad, gsInit, gsUpdate, gsDraw, gsFree, gsUnload;

/*!*****************************************************************************
Initialize the state manager with specified state.

@param startingState
The game state the game should begin on

@return void
*******************************************************************************/
void initializeStateManager(int startingState) {
	current = previous = next = startingState;
	std::cerr << "Initializing State Manager\n";

}

/*!*****************************************************************************
Update the gs function pointers to point to the specified game state's functions
Note: If a new game state is added to the game, please add a switch case in here

@return void
*******************************************************************************/
void updateStateManager() {
	switch (current){
	case(gsSplashScreen):
		gsLoad = loadSplashScreen;
		gsInit = initSplashScreen;
		gsUpdate = updateSplashScreen;
		gsDraw = drawSplashScreen;
		gsFree = freeSplashScreen;
		gsUnload = unloadSplashScreen;
		std::cout << "SPLASHSCREEN" << std::endl;
		break;
	case(gsMainMenu):
		gsLoad = loadMainMenu;
		gsInit = initMainMenu;
		gsUpdate = updateMainMenu;
		gsDraw = drawMainMenu;
		gsFree = freeMainMenu;
		gsUnload = unloadMainMenu;
		std::cout << "MAINMENU" << std::endl;
		break;
	case(gsLevel1):
		gsLoad = loadLevel1;
		gsInit = initLevel1;
		gsUpdate = updateLevel1;
		gsDraw = drawLevel1;
		gsFree = freeLevel1;
		gsUnload = unloadLevel1;
		std::cout << "LEVEL1" << std::endl;
		break;
	case(gsLevel2):
		//gsLoad = loadlevel2;
		//gsInit = initlevel2;
		//gsUpdate = updatelevel2;
		//gsDraw = drawlevel2;
		//gsFree = freelevel2;
		//gsUnload = unloadlevel2;
		//std::cout << "LEVEL2" << std::endl;
		break;
	case(gsLevel3):
		//gsLoad = loadlevel3;
		//gsInit = initlevel3;
		//gsUpdate = updatelevel3;
		//gsDraw = drawlevel3;
		//gsFree = freelevel3;
		//gsUnload = unloadlevel3;
		//std::cout << "LEVEL3" << std::endl;
		break;
	}
}
