#include "Combat.h"

int currentTurn = playerTurn, turnCount = 0;


namespace Combat {

	void createCombatArena(Level* &iArena, enemy* targetEnemy, int& counter) {
		iArena = new Level;
		GridPos playerSpawn = iArena->initialize("CombatArena.txt");
		initCombat(*iArena, Player::playerObj, playerSpawn, targetEnemy);
		currentTurn = playerTurn;
		counter = 0;
		std::cerr << "Combat Arena has been initialized\n"
					<< "Player's Turn\n";


		if (iArena == nullptr) {
			std::cerr << "no arena allocated\n";
		}

	}
	void initCombat(Level &iArena, CharacterObject *player, GridPos playerSpawn, enemy *targetEnemy) {
		//Set Player positionr
		player->gridPos = playerSpawn;
		player->screenPos.x = playerSpawn.x * GRID_SIZE;
		player->screenPos.y = playerSpawn.y * GRID_SIZE; 
		iArena.occupyTile(playerSpawn, player);


		//Set Enemy position
		GridPos enemySpawn{iArena.columns()/2, iArena.rows()/2};
		targetEnemy->enemyObj->gridPos = enemySpawn;
		targetEnemy->enemyObj->screenPos.x = enemySpawn.x * GRID_SIZE;
		targetEnemy->enemyObj->screenPos.y = enemySpawn.y * GRID_SIZE;
		iArena.occupyTile(enemySpawn, targetEnemy->enemyObj);

		//Camera maintain position on Enemy
		AEGfxSetCamPosition(targetEnemy->enemyObj->screenPos.x, targetEnemy->enemyObj->screenPos.y);
		currentTurn = playerTurn;
		turnCount = 0;
		EnemyAI::updateAI(*targetEnemy);
		
	}
	void freeCombatArena(Level* &iArena) {
		delete iArena;
		iArena = nullptr;
		std::cerr << "Combat Arena has been deleted\n";
	}

}

