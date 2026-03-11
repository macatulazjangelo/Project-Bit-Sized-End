#include "SplashScreen.h"
#include <vector>

namespace {

	const Size DIGIPENLOGO{ 1525,445 };
	const float SHOW_TIME{ 2.f };
	const int LOGOS_AMT{ 2 };

	std::vector<InterfaceItem*> InterfaceElements;
	bool settingsOverlay;
	s8 font_CourierNew;
	f64 timer = 0.f;
	int displayedLogoCount = 0;
	bool fadeIn = true;
}

void loadSplashScreen() {
	font_CourierNew = Assets::loadFont("Courier-New");
}

void initSplashScreen() {
	InterfaceElements.push_back(
		new SpriteItem(
			{ 0,0 },
			{ DIGIPENLOGO.width / 1920.f * float(AEGetWindowWidth()),DIGIPENLOGO.height / 1080.f * float(AEGetWindowHeight()) },
			"digipen",
			H_Alignment::center,
			V_Alignment::center));
	//TextItem* score = new TextItem(
	//	{ AEGfxGetWinMaxX(),AEGfxGetWinMaxY()},
	//	.5f,
	//	font_CourierNew,
	//	H_Alignment::right,
	//	V_Alignment::top);
	//score->setContent("SCORE: 1000");
	//InterfaceElements.push_back(score);
}

void updateSplashScreen() {
	if (fadeIn)
		timer += AEFrameRateControllerGetFrameTime();
	else
		timer -= AEFrameRateControllerGetFrameTime();

	InterfaceElements[0]->AlphaPercent(timer / SHOW_TIME);

	if (timer >= SHOW_TIME || timer <= 0) {
		if (!fadeIn)
			++displayedLogoCount;
		fadeIn = !fadeIn;
	}
	else if (AEInputCheckTriggered(AEVK_SPACE)) {
		timer = 0.f;
		++displayedLogoCount;
	}

	if (displayedLogoCount >= LOGOS_AMT)
		next = gsLevel1;
}

void drawSplashScreen() {
	for (InterfaceItem* UI_Item : InterfaceElements)
		UI_Item->render();
}

void freeSplashScreen() {
	for (InterfaceItem* UI_Item : InterfaceElements)
		UI_Item->~InterfaceItem();
}

void unloadSplashScreen() {

}
