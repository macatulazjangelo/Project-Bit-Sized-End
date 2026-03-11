#include "Enemy.h"

AIFNPTR runAI;

//Default ctor
enemy::enemy() : ID{ golem }, detectionRadius{ 0 }, defence{ 0 }, cooldown{ 0 }, active{ true }, godMode{ false },
					enemyObj{ new CharacterObject({0,0}, "player", {GRID_SIZE,GRID_SIZE}, 1)} {
	std::cerr << "Default ctor called\n";
}
//Recommended ctor
enemy::enemy(GridPos spawn, int enemyID, std::string textureFileName, Size size, Level& level)
	: ID{ enemyID }, cooldown{0}, active{ true }, godMode{ false }{
	int tmpHp = 0;
	switch (ID) {
	case(golem):
		detectionRadius = 1;
		tmpHp = 5;
		defence = 0;
		break;
	case(watcher):
		detectionRadius = 1;
		tmpHp = 15;
		defence = 1;
		break;
	case(chad):
		detectionRadius = 1;
		tmpHp = 30;
		defence = 2;
		break;
	default:
		detectionRadius = 1;
		tmpHp = 1;
		defence = 0;
		break;
	}
	enemyObj = new CharacterObject(spawn, textureFileName, size, tmpHp);
	enemyObj->screenOffsetY = CHARACTER_Y_OFFSET;
	enemyObj->alive = true;
	level.occupyTile(spawn, enemyObj);
	std::cout << "Recommended ctor called\n"; 
}

//Dtor
enemy::~enemy() {
	std::cerr << "Enemy destructed\n";
	delete enemyObj;
	enemyObj = nullptr;
}

//Member Functions
void enemy::takeDmg(int dmg) {

	//Invulnerability
	if (godMode) {
		return;
	}


	int damage = dmg - defence;
	if (damage < 0) {
		damage = 0;
	}
	enemyObj->takeDamage(damage);
}
void enemy::clearDetectionTiles() {
	if (detectionTiles.size()) {
		detectionTiles.clear();
		detectionTiles.shrink_to_fit();
	}
}
void enemy::attackKillZones(Level& level, CharacterObject& playerObj, int dmg) {
		if (level.getDetection(playerObj.gridPos)) {
			//playerObj.takeDamage(dmg);
			std::cerr << "Player caught in killzone, taking dmg\n";
		}
		else {
			std::cerr << "Player avoided dmg\n";
		}
		level.resetDetectionFlags();
}
void enemy::reposition(Level& currentLevel, CharacterObject& playerObj) {
	GridPos v{ playerObj.gridPos.x - enemyObj->gridPos.x, playerObj.gridPos.y - enemyObj->gridPos.y };
	
	int moveX{ 0 };
	int moveY{ 0 };
	std::cout << "Vector: " << v.x << '|' << v.y << std::endl;
	
	if (v.x < -1 && v.x > 1) {
		moveX = (v.x/v.x);
	}
	if (v.y < -1 && v.y > 1) {
		moveY = -(v.y/v.y);
	}

	if (moveX || moveY) {
		std::cout << "Enemy Gridpos: " << enemyObj->gridPos.x << '|' << enemyObj->gridPos.y << std::endl;
		enemyObj->setMove(moveX, moveY, currentLevel);
		enemyObj->interpolateMove(1.0f);
		std::cout << "Enemy Gridpos: " << enemyObj->gridPos.x << '|' << enemyObj->gridPos.y << std::endl;
	}

	std::cerr << "Enemy repositioning\n";
}
void enemy::chargingCheckerPattern(Level& level) {
	//Tiles with even row and col index and tiles with odd row and col are set to detection
	for (int i{}, j{};; ++i) {
		j = 0;
		if (!level.isInBounds({ j,i })) {
			break;
		}
		for (; level.isInBounds({ j,i }); ++j) {
			if (i % 2 == 0 && j % 2 == 0) {
				level.setDetection({ j, i }, true);
			}
			else if (i % 2 != 0 && j % 2 != 0) {
				level.setDetection({ j,i }, true);
			}
		}
	}
	std::cerr << "Enemy targeting alternate tiles\n";
}
void enemy::chargingEverything(Level& level) {
	for (int i{ 0 }; i < level.columns(); ++i) {
		for (int j{ 0 }; j < level.rows(); ++j) {
			level.setDetection({ i,j }, true);
		}
	}
	std::cerr << "Dudes gonna hit everything in the arena\n";
}
void enemy::chargingPlayerArea(Level& level, CharacterObject& playerObj) {
		for (int j{ playerObj.gridPos.y - 1 }; j <= playerObj.gridPos.y + 1; ++j) {
			for (int i{ playerObj.gridPos.x - 1 }; i <= playerObj.gridPos.x + 1; ++i) {

				if (!level.isInBounds({ i,j })){
					continue;
				}

				level.setDetection({ i,j }, true);
			}

		}
		std::cerr << "Enemy is targeting player's position\n";
}



void setDetectionTiles(Level &level) {
	
	for (size_t k{ 0 }; k < level.enemyPtrs.size(); ++k) {
			GridPos gridPos = level.enemyPtrs[k]->enemyObj->gridPos;
			int radius = level.enemyPtrs[k]->detectionRadius;


			for (int i{ gridPos.y - radius }; i <= gridPos.y + radius; i++) {
				for (int j{ gridPos.x - radius }; j <= gridPos.x + radius; j++) {
	
					if (!level.isInBounds({ j, i })) {
						continue;
	
					}
					if ((j == gridPos.x && i != gridPos.y) || (i == gridPos.y && j != gridPos.x)) {
						level.setDetection({ j, i }, true);
						addDetectionTile(level.enemyPtrs[k]->detectionTiles, { j,i });
					}	
	
				}
	
			}
	}


	
}
void addDetectionTile(std::vector<GridPos>& tiles, GridPos gridPos) {
	tiles.push_back(gridPos);
}
	

//ENEMY AI functions go here
namespace EnemyAI {

	//Selects what AI to run, depending on the target enemy's ID
	void updateAI(enemy& targetEnemy) {

		std::cerr << "Enemy ID: " << targetEnemy.ID << "\n";
		switch (targetEnemy.ID) {
		case (golem):
			std::cerr << "Load Golem AI\n";
			runAI = golemAI;
			break;
		case(watcher):
			std::cerr << "Load Watcher AI\n";
			runAI = watcherAI;
			break;
		case(chad):
			std::cerr << "Load Chad AI\n" << "A Chad has appeared on the battlefield\n";
			runAI = chadAI;
			break;
		default:
			std::cerr << "No AI to run\n";
			break;
		}
	}

	//The different AI types for enemies to run
	void golemAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel) {

		if (targetEnemy.cooldown) {
			std::cerr << "Cooling down\n";
			--targetEnemy.cooldown;
			return;
		}

		if (turnCount == 0 || turnCount == 1) {
			
			//playerObj.takeDamage(1);
			std::cerr << "Enemy hits the player softly\n"
						<< "Player HP: " << playerObj.getHealth() << "\n";
		}else if (turnCount == 2) {
			//Set the visual feedback
			targetEnemy.chargingCheckerPattern(currentLevel);
			std::cerr << "Enemy is charging something\n";
			targetEnemy.cooldown = 1;
		}else if (turnCount == 3) {
			//Check if player is on a danger tile
			targetEnemy.attackKillZones(currentLevel, playerObj, 2);
			std::cerr << "Enemy smacked the player hard\n";
			targetEnemy.cooldown = 1;
		}
		else if (turnCount == 4) {
			targetEnemy.reposition(currentLevel, playerObj);
		}

		if (turnCount == 4) {
			turnCount = 0;
		}
		else {
			++turnCount;
		}

	}

	void watcherAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel) {

		if (targetEnemy.cooldown) {
			--targetEnemy.cooldown;
			std::cerr << "Cooling down\n";
			return;
		}


		std::cerr << "Turn Counter: " << turnCount << std::endl;
		if (playerObj.gridPos.x >= targetEnemy.enemyObj->gridPos.x - 1 && playerObj.gridPos.x <= targetEnemy.enemyObj->gridPos.x + 1 &&
			playerObj.gridPos.y >= targetEnemy.enemyObj->gridPos.y - 1 && playerObj.gridPos.y <= targetEnemy.enemyObj->gridPos.y + 1) {
			//sweep attack
			std::cerr << "Enemy is sweeping\n";
			//playerObj.takeDamage(1);
			targetEnemy.cooldown = 1;


		}
		else {
			if (turnCount == 0 || turnCount == 1) {
				targetEnemy.godMode = false;
				//playerObj.takeDamage(1);
				std::cerr << "Enemy hits the player softly\n"
							<< "Player HP: " << playerObj.getHealth() << "\n";
			}else if (turnCount == 2 || turnCount == 3) {
				//Set the visual feedback
				targetEnemy.godMode = true;
				std::cerr << "Enemy is defending itself\n";
			}
			else if (turnCount == 4) {
				//Check if player is on a danger tile
				targetEnemy.godMode = false;
				targetEnemy.chargingPlayerArea(currentLevel, playerObj);

			}
			else if(turnCount == 5){
				std::cerr << "Enemy smacked the player hard\n"
							<< "Player HP: " << playerObj.getHealth() << "\n";
				targetEnemy.attackKillZones(currentLevel, playerObj, 3);
			}
			else if (turnCount == 6 || turnCount == 7) {
				targetEnemy.godMode = true;
				std::cerr << "Enemy is defending itself\n";

			}

			if (turnCount == 7) {
				turnCount = 0;
			}
			else {
				turnCount++;
			}
			


		}






	}

	void chadAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel) {
		if (targetEnemy.cooldown) {
			std::cerr << "Cooling down\n";
			--targetEnemy.cooldown;
			return;
		}


		switch (turnCount) {
		case(1):
			targetEnemy.chargingPlayerArea(currentLevel, playerObj);
			break;
		case(2):
			targetEnemy.attackKillZones(currentLevel, playerObj, 2);
			break;
		case(3):
			targetEnemy.chargingEverything(currentLevel);
			targetEnemy.cooldown = 2;
			break;
		case(4):
			targetEnemy.attackKillZones(currentLevel, playerObj, 2);
			break;
		case(5):
		case(6):
			targetEnemy.godMode = true;
			std::cerr << "Enemy is invulnerable\n";
			break;
		case(7):
			targetEnemy.godMode = false;
			break;
		case(8):
			targetEnemy.chargingPlayerArea(currentLevel, playerObj);
			break;
		case(9):
			targetEnemy.attackKillZones(currentLevel, playerObj, 2);
			break;
		case(10):
			targetEnemy.reposition(currentLevel, playerObj);
			break;
			
		}

		if (turnCount == 10) {
			turnCount = 0;
		}
		else {
			turnCount++;
		}

	}

}
