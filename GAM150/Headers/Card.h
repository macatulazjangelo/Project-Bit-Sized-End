
#ifndef CARD_HEADER
#define CARD_HEADER
#include <vector>
#include "Objects.h"
#include "UI.h"
#include <iostream>
#define DECK_SIZE 30

namespace CardDeck {

	struct Card
	{
		// Create a variable to store the card cost
		int cardCost = 0;
		// Create a variable to store the card attack
		int cardDmg = 0;
		// Create a variable to store the card movement
		int cardMovement = 0;
		// Create a variable to store the card health
		bool cardBlock = false;
		// Create a variable to store the card used
		bool cardUsed = false;
		// Create a variable to store the card type
		std::string cardType = "";
		std::string name = "";

	};

	struct Deck
	{
		// Create a vector to store the cards
		std::vector<Card> cards;
		// Create a variable to store the deck size
		int deckSize = 0;
		// Create a variable to store the max deck size
		int maxDeckSize = 0;

		CardObject* deckObj;
		InterfaceItem* deckFace;
	};

	struct hand
	{
		// Create a vector to store the cards from deck
		
		std::vector<Deck> mainHand;
		// Create a variable to store the deck size
		int currentHandSize = 0;
		// Create a variable to store the max deck size
		int maxHandSize = 0;

		CardObject* handObj;
		InterfaceItem* handFace;
	};

	//DECK FUNCTIONS
	Deck* initializeDeck(GridPos gridPos, Size size, Level &currentLevel);
	Deck* displayDeck(std::vector<Card> mainDeck);

	//Logic Functions to Implement first
	void createBaseDeck(Deck& deck); //Starting Deck Players use at first
	void addCardsToDeck(Card cards); //Add cards to the deck
	void shuffleDeck(Deck& deck); //Change the order of cards in the deck, everytime the function is called.
	void drawCardsAtStart(Deck& deck, std::vector<Card>& hand, int numCardsToDraw); //Initial Drawing of Cards at the start of battle.
	void drawCardPerTurn(Deck& deck, std::vector<Card>& hand); //Draw a card per turn
	void deleteCard(std::vector<Card> mainDeck); //Delete the first card of the deck whenever drawCard function is called.


	bool canDrawCards(const std::vector<Card>& hand); //Checks the number of Cards Player is holding.

	//HAND FUNCTIONS
	hand* initializeHand(GridPos gridPos, Size size, Level &currentLevel);	
	hand* displayhand(std::vector<Deck> handDeck, int currentHandSize);
	hand* drawCard(std::vector<Deck> mainDeck); //Always draw the first card of the MainDeck


	//void deleteDeck(deck* deckPtr);
	//void deleteHand(hand* handPtr);
}
#endif
/*
//Create a class for the card object
class Card {
public:
	//Create a variable to store the card cost
	int cardCost = 0;
	//Create a variable to store the card attack
	int cardAttack = 0;
	//Create a variable to store the card movement
	int cardMovement = 0;
	//Create a variable to store the card health
	bool cardBlock = false;
	//Create a variable to store the card used
	bool cardUsed = false;
	//Create a variable to store the card type
	std::string cardType = "";

};

//Create a class for the deck object
class Deck {
public:
	std::vector<Card*> mainDeck;
	std::vector<Card*> discardPile;


	//Create a function to initialize the deck
	void initializeMainDeck() {
		//Create a for loop to make a deck of cards
		for (int i = 0; i < 10; i++) {
			//Create a card of type attack
			Card* card = new Card();
			card->cardType = "Attack";
			card->cardCost = 2;
			card->cardAttack = 2;
			//Add the card to the deck
			mainDeck.push_back(card);
		}

		//Create a for loop to make a deck of cards
		for (int i = 0; i < 10; i++) {
			//Create a card of type movement
			Card* card = new Card();
			card->cardType = "Movement";
			card->cardCost = 2;
			card->cardMovement = 2;
			card->cardBlock = false;
			//Add the card to the deck
			mainDeck.push_back(card);
		}

		//Create a for loop to make a deck of cards
		for (int i = 0; i < 10; i++) {
			//Create a card of type block
			Card* card = new Card();
			card->cardType = "Block";
			card->cardBlock = true;
			//Add the card to the deck
			mainDeck.push_back(card);
		}
	}

	//Create a function to initialize the discard pile
	void initializeDiscardPile(Card *card) {
		//Add the card to the discard pile
		discardPile.push_back(card);
	}



};

//Create a class for hand object
class Hand {
public:
	std::vector<Card*> hand;
	//Create a function to initialize the hand
	void initializeHand(std::vector<Card*> mainDeck)
	{
		//Place first 3 cards from main deck into hand
		for (int i = 0; i < 3; i++)
		{
			//Add the card to the hand
			hand.push_back(mainDeck[i]);
		}
	}

	//Create a function to draw a card
	void drawCard(std::vector<Card*> mainDeck)
	{
		hand.push_back(mainDeck[0]); //Always draw the first card of the deck
	}

	//Create a function to use a card
	void castCard(std::vector<Card*> hand);
};
*/
