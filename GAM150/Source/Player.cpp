#include "Player.h"

namespace Player {
	unsigned int gold;
	unsigned int maxEnergy;
	unsigned int currentEnergy;
	CharacterObject* playerObj;

	void initializePlayer(GridPos gridPos, Level level){
		gold = 0;
		maxEnergy = 3;
		currentEnergy = maxEnergy;
		playerObj = new CharacterObject(gridPos, "player", { GRID_SIZE,GRID_SIZE }, 3);
		level.occupyTile(gridPos, playerObj);
		//mainDeck = new Deck();
		//mainDeck->initialize(DECK_SIZE);
	}

	void destroyPlayer(){
		delete playerObj;
		//mainDeck->destroy();
	}
}
