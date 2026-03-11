#ifndef EVENTS_HEADER
#define EVENTS_HEADER

#include "Cards.h"
#include "Objects.h"

//code in a chest 
// fill the chest up with items 
//  gold 
//	cards 
//add a locked or unlocked feature 
//maybe a trapped feature 


class Chest {
	unsigned int gold;
	bool locked;
	bool trapped;
	GameObject* chestObj;
};


#endif 