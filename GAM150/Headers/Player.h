#ifndef PLAYER_HEADER
#define PLAYER_HEADER

#include "Card.h"
#include "Objects.h"
#include "Types.h"
#include "Assets.h"
#include "Map.h"

namespace Player {
	//Deck* mainDeck;
	extern unsigned int gold;
	extern unsigned int maxEnergy;
	extern unsigned int currentEnergy;
	extern CharacterObject* playerObj;
	//Deck* discardPile;
	//Deck* drawPile;

	void initializePlayer(GridPos gridPos, Level level);
	void destroyPlayer();


	//static void combatStart() {
	//	//drawPile->initialize(mainDeck->maxDeckSize);
	//	//discardPile->initialize(mainDeck->maxDeckSize);
	//}

	//static void combatEnd() {

	//}
};


#endif