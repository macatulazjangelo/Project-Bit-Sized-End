#pragma once
#ifndef ENEMY_HEADER
#define ENEMY_HEADER

#include "Objects.h"
#include <iostream>
#include <vector>


//Forward Declarations
class CharacterObject;


enum enemyType { golem, watcher, chad}; 

enum AIState {normal, defensive, aggressive};

using AIFNPTR = void(*)(int&, CharacterObject&, enemy&, Level&);
extern AIFNPTR runAI;

struct enemy{

		int ID = 0;
		int detectionRadius;
		int defence;
		int cooldown;
		bool active;
		bool godMode;
		CharacterObject* enemyObj;
		std::vector<GridPos> detectionTiles;

		
		enemy();
		enemy(enemy const&) = delete;
		enemy& operator=(enemy const&) = delete;
		enemy(GridPos, int, std::string, Size, Level&); //Use this constructor always
		~enemy();


		//Member Functions
		/*!*****************************************************************************
		Make the enemy take damage 
		Note: Damage Calculation: 
				NET Damage = RAW Damage - Defence

		@param [in] dmg
			The amount of RAW damage dealt to enemy

		@return void
		*******************************************************************************/
		void takeDmg(int dmg);
		/*!*****************************************************************************
		Deal damage to player if player is in killzone (on a flagged tile)

		@param [in] currentLevel
			Reference to the arena Level

		@param [in] playerObj
			Reference to the character object of the player

		@param [in] dmg
			Amount of damage to apply to player

		@return void
		*******************************************************************************/
		void attackKillZones(Level& currentLevel, CharacterObject& playerObj, int dmg);
		/*!*****************************************************************************
		Clears an enemy's entire vector of detection tile GridPos: 
		1. Clears the entire vector 
		2. Shrinks its size to 0

		@return void
		*******************************************************************************/
		void clearDetectionTiles();
		/*!*****************************************************************************
		Make enemy reposition itself closer to player by 1 tile

		@param [in] currentLevel
			Reference to the combat arena Level

		@param [in] playerObj
			Reference to the player's character object

		@return void
		*******************************************************************************/
		void reposition(Level& currentLevel, CharacterObject& playerObj);

		//Patterns
		/*!*****************************************************************************
		Create killzone that is a checker pattern (alternate tiles)

		@param [in] currentLevel
			Reference to the combat arena Level

		@return void
		*******************************************************************************/
		void chargingCheckerPattern(Level& currentLevel);
		/*!*****************************************************************************
		Flags the player's tile and surrounding tiles of radius of 1 into a killzone

		@param [in] currentLevel
			Reference to the combat arena Level

		@param [in] playerObj
			Reference to the player's character object

		@return void
		*******************************************************************************/
		void chargingPlayerArea(Level& currentLevel, CharacterObject& playerObj);
		/*!*****************************************************************************
		Flags the entire arena as a killzone

		@param [in] currentLevel
			Reference to the combat arena Level

		@return void
		*******************************************************************************/
		void chargingEverything(Level& currentLevel);


};




// New AI functions go here
namespace EnemyAI {

	/*!*****************************************************************************
	Update AI function pointer to point to correct AI function based on specified enemy's ID
	Note: for every new type of enemy created, a corresponding switch case must be added

	@param [in] targetEnemy
		Reference to the opponent in the active fight

	@return void
	*******************************************************************************/
	void updateAI(enemy& targetEnemy);
	
	/*!*****************************************************************************
	AI for the Golem enemy

	@param [in] turnCount
		Reference to an int variable that stores the current turn count for the enemy

	@param [in] playerObj
		Reference to the character object of the player

	@param [in] targetEnemy
		Reference to the opponent in the active fight

	@param [in] currentLevel
		Reference to the combat arena Level

	@return void
	*******************************************************************************/
	void golemAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel);
	/*!*****************************************************************************
	AI for the Sentry Golem enemy

	@param [in] turnCount
		Reference to an int variable that stores the current turn count for the enemy

	@param [in] playerObj
		Reference to the character object of the player

	@param [in] targetEnemy
		Reference to the opponent in the active fight

	@param [in] currentLevel
		Reference to the combat arena Level

	@return void
	*******************************************************************************/
	void watcherAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel);
	/*!*****************************************************************************
	AI for the CHAD

	@param [in] turnCount
		Reference to an int variable that stores the current turn count for the enemy

	@param [in] playerObj
		Reference to the character object of the player

	@param [in] targetEnemy
		Reference to the opponent in the active fight

	@param [in] currentLevel
		Reference to the combat arena Level

	@return void
	*******************************************************************************/
	void chadAI(int& turnCount, CharacterObject& playerObj, enemy& targetEnemy, Level& currentLevel);

}




/*!*****************************************************************************
Sets the detection flag of tiles surrounding an enemy. 
Populates the GridPos vector within the enemy with the grid positions of the tiles that are attached to it.

@param level
Reference to the current level

@return void
*******************************************************************************/
void setDetectionTiles(Level& level);
/*!*****************************************************************************
Adds an element to specified enemy's GridPos vector

@param tiles
Reference to a vector of tiles that a tile will be added to

@param gridPos
The values of the gridPos element to add

@return void
*******************************************************************************/
void addDetectionTile(std::vector<GridPos>& tiles, GridPos gridPos);



#endif // !ENEMY_HEADER