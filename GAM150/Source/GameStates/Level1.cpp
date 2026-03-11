#include "Level1.h"
/////////////////////////////////////////////////
//STATIC VARIABLES
namespace {
	Level* level1 = nullptr;
	Level* combatArena = nullptr;
	CharacterObject* playerObj = nullptr;

	//Temp storage of player and opponent positions
	GridPos tmpEnemyGridPos;
	Position tmpEnemyScreenPos;
	GridPos tmpPlayerGridPos;
	Position tmpPlayerScreenPos;

	//int enemyCounter = 0;
	float moveCooldown = 0.0f;

	//Track if in combat or not
	bool combatMode = false;

}
/////////////////////////////////////////////////

void loadLevel1() {
	level1 = new Level;
	if (!level1) {
		//cant alloc mem
		std::cerr << "memory not allocated\n";
	}

	std::cerr << "Load Level 1\n";
}

void initLevel1() {

	//Player initialization
	GridPos playerSpawn = level1->initialize("Level1.txt");
	Player::initializePlayer(playerSpawn, *level1);
	playerObj = Player::playerObj;
	playerObj->screenOffsetY = CHARACTER_Y_OFFSET;
	std::cerr << "Initialize Level 1\n";

	//UI STUFF ********************************* CARDS HERE **********************************
	//std::cerr << "Initialize UI\n";
	//InterfaceItem topbar = InterfaceItem({ AEGfxGetWinMaxX(),AEGfxGetWinMaxY() }, { float(AEGetWindowWidth()),100 }, "", H_Alignment::right);
	//GridPos deckSpawn = playerSpawn;
	//deckSpawn.x += 10;
	//CardDeck::deck* testDeck = CardDeck::initializeDeck(deckSpawn, { GRID_SIZE,GRID_SIZE }, *level1);
	//testDeck->deckObj->screenOffsetY = CHARACTER_Y_OFFSET;
	//InterfaceItem deckFace = InterfaceItem({ 0,0 }, { float(AEGetWindowWidth()),50 }, "player", H_Alignment::center);
	//if (testDeck == nullptr)
	//{
	//	return;
	//}

	//Turn on detection tiles for all enemies in level
	setDetectionTiles(*level1);
	std::cerr << "Number of enemies: " << level1->enemyPtrs.size() << std::endl;

	enemyCounter = (int)level1->enemyPtrs.size();

}

void updateLevel1() {
	///////////////////
	// Game loop update

	if (!combatMode) {
		//Movement
		if (moveCooldown >= MOVE_COOLDOWN)
		{
			if (AEInputCheckCurr(AEVK_A)) {
				Player::playerObj->setMove(-1, 0, *level1);
				moveCooldown = 0;
			}
			else if (AEInputCheckCurr(AEVK_D)) {
				Player::playerObj->setMove(1, 0, *level1);
				moveCooldown = 0;
			}
			else if (AEInputCheckCurr(AEVK_W)) {
				Player::playerObj->setMove(0, 1, *level1);
				moveCooldown = 0;
			}
			else if (AEInputCheckCurr(AEVK_S)) {
				Player::playerObj->setMove(0, -1, *level1);
				moveCooldown = 0;
			}
		}
		else if (moveCooldown < MOVE_COOLDOWN)
		{
			moveCooldown += float(AEFrameRateControllerGetFrameTime());
			Player::playerObj->interpolateMove(moveCooldown / MOVE_COOLDOWN);
			AEGfxSetCamPosition(Player::playerObj->screenPos.x, Player::playerObj->screenPos.y);
		}

		//Upon detection, enter combat mode
		if (level1->getDetection(Player::playerObj->gridPos) && AEInputCheckTriggered(AEVK_Y)) {
			//Find the linked enemy to send to combat arena
			for (size_t i{ 0 }; i < level1->enemyPtrs.size(); ++i) {
				for (size_t j{ 0 }; j < level1->enemyPtrs[i]->detectionTiles.size(); ++j) {
					if (level1->enemyPtrs[i]->detectionTiles[j].x == Player::playerObj->gridPos.x &&
						level1->enemyPtrs[i]->detectionTiles[j].y == Player::playerObj->gridPos.y) {
						opponent = level1->enemyPtrs[i];
						break;
					}
				}

			}

			//Store enemy and player original positions in level
			tmpEnemyGridPos = opponent->enemyObj->gridPos;
			tmpEnemyScreenPos = opponent->enemyObj->screenPos;
			tmpPlayerGridPos = Player::playerObj->gridPos;
			tmpPlayerScreenPos = Player::playerObj->screenPos;
			combatMode = true;
			Combat::createCombatArena(combatArena, opponent, turnCount);
			
		}
	}
	else {
		if (currentTurn == playerTurn) {
			//play a card which will deal a damage to enemy and costs 1 energy
			if (AEInputCheckTriggered(AEVK_E)) {

				Player::currentEnergy--;
				opponent->enemyObj->takeDamage(1);
				std::cerr << "Player played a card, energy left: " << Player::currentEnergy << "\n"
					<< "Enemy's Health: " << opponent->enemyObj->getHealth() << "\n";

			}
			//Skip turn
			if (AEInputCheckTriggered(AEVK_2)) {
				currentTurn = enemyTurn;
				Player::currentEnergy = Player::maxEnergy;
				std::cerr << "Skip Turn\n"
							<< "Enemy's Turn-----\n";
			}

			//Check if player has used all energy, if so switch to enemy turn
			if (Player::currentEnergy == 0) {
				currentTurn = enemyTurn;
				Player::currentEnergy = Player::maxEnergy;
				std::cerr << "Enemy's turn-----\n" << "Player's turn-----\n";
			}
		}
		else if (currentTurn == enemyTurn) {
			//Run AI upon button click (for debug purposes)
			if (AEInputCheckTriggered(AEVK_E)) {
				runAI(turnCount, *Player::playerObj, *opponent, *combatArena);
				currentTurn = playerTurn;
				std::cerr << "Player's Turn-----\n";
			}
		}

		//Simulate Running away
		if (AEInputCheckTriggered(AEVK_Q)) {
			std::cerr << "You ran away?! >:(\n";
			combatMode = false;
			Player::playerObj->gridPos = tmpPlayerGridPos;
			Player::playerObj->screenPos = tmpPlayerScreenPos;
			AEGfxSetCamPosition(Player::playerObj->screenPos.x, Player::playerObj->screenPos.y);
			opponent->enemyObj->gridPos = tmpEnemyGridPos;
			opponent->enemyObj->screenPos = tmpEnemyScreenPos;
			std::cerr << "Enemy GridPos: " << opponent->enemyObj->gridPos.x << '|' << opponent->enemyObj->gridPos.y << std::endl;
			Combat::freeCombatArena(combatArena);
		}

		//Simulate enemy killed
		if (!opponent->enemyObj->alive || AEInputCheckTriggered(AEVK_K)) {
			std::cerr << "Enemy has been killed\n";
			combatMode = false;
			Player::playerObj->gridPos = tmpPlayerGridPos;
			Player::playerObj->screenPos = tmpPlayerScreenPos;
			AEGfxSetCamPosition(Player::playerObj->screenPos.x, Player::playerObj->screenPos.y);
			for (size_t i = 0; i < opponent->detectionTiles.size(); ++i) {
				level1->setDetection(opponent->detectionTiles[i], false);
			}
			std::cerr << "detection tiles toggled\n";
			opponent->active = false;
			for (size_t i{ 0 }; i < level1->enemyPtrs.size(); ++i) {
				if (!level1->enemyPtrs[i]->active) {
					level1->emptyTile(tmpEnemyGridPos);
					level1->enemyPtrs.erase(level1->enemyPtrs.begin() + i);
					break;
				}
			}

			std::cerr << "Enemies left: " << level1->enemyPtrs.size() << std::endl;

			Combat::freeCombatArena(combatArena);
		}
	}







	// Game loop update end
	///////////////////////

}

void drawLevel1() {
	//////////////////
	// Game loop draw
	if (!combatMode) {
		level1->renderMap();
		//test.renderMap();
		level1->renderObjects();
		//test.renderObjects();

	}
	else {
		// DRAW CARD OBJECTS DURING FIGHT TIME
		if (combatArena == nullptr) {
			AE_ASSERT_MESG(combatArena, "Arena not allocated\n");
		}
		else {
			combatArena->renderMap();
			combatArena->renderObjects();
		}
			
	}
	// Game loop draw end
	/////////////////////

}

void freeLevel1() {
	std::cerr << "Free level 1\n";
	delete level1;
	level1 = nullptr;
	std::cerr << "level deleted\n";

	if (combatArena != nullptr) {
		delete combatArena;
		combatArena = nullptr;
	}
}

void unloadLevel1() {
	std::cerr << "Unload Level 1\n";
}

/////////////////
//DEPRECATED
void createCombatArena() {
	combatArena = new Level;
	GridPos playerSpawnPoint = combatArena->initialize("CombatArena.txt");
	Combat::initCombat(*combatArena, Player::playerObj, playerSpawnPoint, opponent);
	currentTurn = playerTurn;
	turnCount = 0;

	std::cerr << "Combat Arena has been initialized\n"
				<< "Player's Turn\n";

}
void freeCombatArena() {
	delete combatArena;
	combatArena = nullptr;
	std::cerr << "Combat Arena has been deleted\n";
}




