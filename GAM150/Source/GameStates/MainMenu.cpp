#include "MainMenu.h"
#include <vector>

namespace{
	std::vector<InterfaceItem> InterfaceElements;
	const Size DIGIPENLOGO{ 1525,445 };
	bool settingsOverlay;
}

void loadMainMenu() {
	Assets::loadFont("Courier-New");
}

void initMainMenu() {
	settingsOverlay = false;
}

void updateMainMenu() {
}

void drawMainMenu() {
}

void freeMainMenu() {
}

void unloadMainMenu() {

}
