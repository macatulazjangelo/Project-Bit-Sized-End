#pragma once

#ifndef COMBAT_HEADER
#define COMBAT_HEADER

#include "StateManager.h"
#include "Enemy.h"

enum turn{ playerTurn, enemyTurn};

extern int currentTurn, turnCount;
extern enemy* opponent;

namespace Combat {
	/*!*****************************************************************************
	Dynamically allocate memory for a Level that is the combat arena.
	Initialize the level.
	Initialize combat phase.

	@param [in] iArena
	Reference to a a level pointer that will point to the Level that has been allocated

	@param [in] targetEnemy
	Pointer to the opponent that the player is going to fight

	@param [in] counter
	Reference to an int variable that contains the turn counter

	@return void
	*******************************************************************************/
	void createCombatArena(Level* &iArena, enemy* targetEnemy, int& counter);

	/*!*****************************************************************************
	Initializes Combat Phase by setting positions for Player, Camera and Enemy(s). Also helps to set-up anything important for the AI algorithm to run

	@param [in] iArena
	Reference to the arena Level

	@param [in] player
	Pointer to the character object of the Player

	@param [in] playerSpawn
	Location of where the player should spawn in terms of GRID Position

	@param [in] targetEnemy
	Pointer to the enemy that player will be fighting

	@return void
	*******************************************************************************/
	void initCombat(Level& iArena, CharacterObject* player, GridPos playerSpawn, enemy* targetEnemy);

	/*!*****************************************************************************
	Free the memory allocated to the combat arena. 
	Note: Make sure that input pointer is valid and is pointing to a block of allocated memory on free store heap

	@param [in] iArena
	Reference to a a level pointer that points to the Level that had been allocated

	@return void
	*******************************************************************************/
	void freeCombatArena(Level* &iArena);


}

#endif // !COMBAT_HEADER

