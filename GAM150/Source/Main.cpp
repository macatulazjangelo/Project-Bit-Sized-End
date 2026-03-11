// ---------------------------------------------------------------------------
// includes
#include "AEEngine.h"
#include "StateManager.h"
// ---------------------------------------------------------------------------

enemy* opponent = nullptr;
GridPos arenaStartPos = { 0,0 };
int enemyCounter{ 0 };

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	///////////////////
	//Globals start
	
	
	//Globals end
	//////////////////

	/////////////////
	// Initialization
	// Using custom window procedure
	AESysInit(hInstance, nCmdShow, 1920, 1080, 1, 60, true, NULL);


	// Changing the window title
	AESysSetWindowTitle("Dungeonite");

	// reset the system modules
	AESysReset();
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	initializeStateManager(gsSplashScreen);
	
	// Initialization end
	/////////////////////


	////////////////////////////
	// Loading textures (images)
	// Loading textures (images) end
	//////////////////////////////////


	////////////////////////////////
	// Creating the objects (Shapes)

	// Creating the objects (Shapes) end
	////////////////////////////////////

	AEGfxSetBlendMode(AE_GFX_BM_BLEND);

	//Application Loop
	while (current != gsQuit)
	{
			if (current == gsRestart) {
				current = previous;
				next = current;
			}
			else {
				updateStateManager();
				gsLoad();				//LOAD LEVEL
			}
			gsInit();					//INITIALIZE LEVEL
			while (current == next) {
				AESysFrameStart();
				AEInputUpdate();

				//handle input
				// check if forcing the application to quit
				if (AEInputCheckTriggered(AEVK_ESCAPE) || 0 == AESysDoesWindowExist()) {
					std::cerr << "Quit\n";
					next = gsQuit;
				}
			
				gsUpdate();				//UPDATE LEVEL
				gsDraw();				//DRAW LEVEL
				AESysFrameEnd();
			}
			gsFree();					//FREE LEVEL
			if (next != gsRestart)
				gsUnload();				//UNLOAD LEVEL
			previous = current;
			current = next;
	}	
	Assets::destroyMeshes();
	std::cerr << "Destroyed meshes\n";
	Assets::unloadSprites();
	std::cerr << "Unloaded sprites\n";
	Assets::unloadFonts();				//UNLOAD FONTS
	AESysExit();						//FREE SYSTEM

	return 0;
	
}