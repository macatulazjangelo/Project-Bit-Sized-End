// ---------------------------------------------------------------------------
// includes

#include "AEEngine.h"
#include "Objects.h"
#include "Cards.h"
#include "Easing.h"
#include "Player.h"
#include "Graphics.h"
#include "Map.h"

// ---------------------------------------------------------------------------

#define MOVE_COOLDOWN 0.2f

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	///////////////////////
	// Variable declaration 
	int gGameRunning = 1;
	AEGfxTexture* playerSprite;
	AEGfxTexture* playerSpriteleft;
	AEGfxTexture* playerSpriteright;
	AEGfxTexture* playerSpriteback;
	AEGfxTexture* tileSprite;
	AEGfxTexture* wallSprite;
	AEGfxVertexList* gridMesh;
	AEGfxVertexList* playerMesh;
	AEGfxVertexList* wallMesh;
	GridPos startPos;
	float moveCD = 0;
	Level level;
	// Variable declaration end
	///////////////////////////


	/////////////////
	// Initialization
	// Using custom window procedure
	AESysInit(hInstance, nCmdShow, 1920, 1080, 1, 60, true, NULL);


	// Changing the window title
	AESysSetWindowTitle("Dungeonite");

	// reset the system modules
	AESysReset();
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	// Initialization end
	/////////////////////


	////////////////////////////
	// Loading textures (images)
	playerSprite = AEGfxTextureLoad("Assets\\Art\\playertest.png");
	AE_ASSERT_MESG(playerSprite, "Failed to create playerSprite!!");
	tileSprite = AEGfxTextureLoad("Assets\\Art\\tile.png");
	AE_ASSERT_MESG(tileSprite, "Failed to create tileSprite !!");
	wallSprite = AEGfxTextureLoad("Assets\\Art\\wall.png");
	AE_ASSERT_MESG(tileSprite, "Failed to create wallSprite !!");
	// Loading textures (images) end
	//////////////////////////////////


	////////////////////////////////
	// Creating the objects (Shapes)	
	gridMesh = Graphics::CreateRectangleMesh(GRID_SIZE, GRID_SIZE);
	playerMesh = Graphics::CreateRectangleMesh(GRID_SIZE, GRID_SIZE, 0.1, 0.125);
	wallMesh = Graphics::CreateRectangleMesh(GRID_SIZE, GRID_SIZE*3.f/2.f);
	startPos = level.initialize("Level1.txt", tileSprite, wallSprite, wallMesh);
	level.tileSprite = tileSprite;
	Player::initializePlayer(startPos,playerSprite,playerMesh);
	Player::playerObj->screenOffsetY = GRID_SIZE / 3.f;
	level.occupyTile(startPos, Player::playerObj);
	// Creating the objects (Shapes) end
	////////////////////////////////////


	//////////////////////////////////
	// Creating Fonts	

	// Creating Fonts end
	//////////////////////////////////


	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	// Game Loop
	while (gGameRunning)
	{
		// Informing the system about the loop's start
		AESysFrameStart();

		// Handling Input
		AEInputUpdate();

		///////////////////
		// Game loop update
		if (moveCD >= MOVE_COOLDOWN)
		{
			if (AEInputCheckCurr(AEVK_A)) {
				Player::playerObj->setMove(-1, 0, level);
				moveCD = 0;
				Player::playerObj->changeSprite(0,0);
			}
			else if (AEInputCheckCurr(AEVK_D)) {
				Player::playerObj->setMove(1, 0, level);
				moveCD = 0;
				Player::playerObj->changeSprite(0.3,0.25);
			}
			else if (AEInputCheckCurr(AEVK_W)) {
				Player::playerObj->setMove(0, 1, level);
				moveCD = 0;
				Player::playerObj->changeSprite(1,1);
			}
			else if (AEInputCheckCurr(AEVK_S)) {
				Player::playerObj->setMove(0, -1, level);
				moveCD = 0;
				Player::playerObj->changeSprite(0,0.5);
			}
		}
		else if (moveCD < MOVE_COOLDOWN)
		{
			moveCD += float(AEFrameRateControllerGetFrameTime());
			Player::playerObj->interpolateMove(moveCD / MOVE_COOLDOWN);
			AEGfxSetCamPosition(Player::playerObj->screenPos.x, Player::playerObj->screenPos.y);
		}
		// Game loop update end
		///////////////////////
		//////////////////
		// Game loop draw
		level.renderMap(gridMesh);
		level.renderObjects();
		// Game loop draw end
		/////////////////////


		// Informing the system about the loop's end
		AESysFrameEnd();

		// check if forcing the application to quit
		if (AEInputCheckTriggered(AEVK_ESCAPE) || 0 == AESysDoesWindowExist())
			gGameRunning = 0;
	}
	Player::playerObj->destroy();
	AEGfxTextureUnload(playerSprite);
	// free the system
	AESysExit();
}