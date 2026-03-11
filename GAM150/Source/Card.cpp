#include "Card.h"
#include "Assets.h"

namespace CardDeck
{
    void createBaseDeck(Deck& deck) //Used to create a Basic Deck
    {
        // Initialize the deck by storing it wtih 4 basic cards
        Card attackCard, rangeCard, blockCard, moveCard;
        attackCard.name = "Melee";
        attackCard.cardType = "Attack";
        attackCard.cardDmg = 1;
        attackCard.cardCost = 2;
        attackCard.cardMovement = 0;
        attackCard.cardBlock = false;
        attackCard.cardUsed = false;

        rangeCard.name = "Range";
        rangeCard.cardType = "Attack";
        rangeCard.cardDmg = 1;
        rangeCard.cardCost = 2;
        rangeCard.cardMovement = 1;
        rangeCard.cardBlock = false;
        rangeCard.cardUsed = false;

        blockCard.name = "Shield";
        blockCard.cardType = "Block";
        blockCard.cardDmg = 0;
        blockCard.cardCost = 1;
        blockCard.cardMovement = 0;
        blockCard.cardBlock = true;
        blockCard.cardUsed = false;

        moveCard.name = "Move";
        moveCard.cardType = "Movement";
        moveCard.cardDmg = 0;
        moveCard.cardCost = 1;
        moveCard.cardMovement = 1;
        moveCard.cardBlock = false;
        moveCard.cardUsed = false;

        // Add the cards to the deck
        for (int i = 0; i < 10; i++)
        {
            deck.cards.push_back(attackCard);
        }

        for (int i = 0; i < 10; i++)
        {
            deck.cards.push_back(rangeCard);
        }

        for (int i = 0; i < 10; i++)
        {
            deck.cards.push_back(blockCard);
        }

        for (int i = 0; i < 10; i++)
        {
            deck.cards.push_back(moveCard);
        }
    }

    void shuffleDeck(Deck& deck) //Shuffle the Order of Cards in the Deck
    {
        srand(time(NULL)); // Seed the random number generator. NOTE: always use this before using rand() or rand() will always return the same number.
        Deck shuffleDeck; // Create a new deck to shuffle
        while (!deck.cards.empty()) //Checks if deck is empty
        {
            size_t randomIndex = rand() % deck.cards.size(); //Generate random index
            shuffleDeck.cards.push_back(deck.cards[randomIndex]); //Add card to shuffle deck
            deck.cards.erase(deck.cards.begin() + randomIndex); //Remove card from original deck
        }

        deck = shuffleDeck; //Set original deck to shuffled deck
    }

    void drawCardsAtStart(Deck& deck, std::vector<Card>& hand, int numCardsToDraw)
    {
        for (int i = 0; i < numCardsToDraw; i++) //Draw numCards cards
        {
            hand.push_back(deck.cards[i]); //Add card to hand
            deck.cards.erase(deck.cards.begin() + i); //Remove card from deck
        }
    }

    void drawCardPerTurn(Deck& deck, std::vector<Card>& hand) //Draw a card per turn
    {
        hand.push_back(deck.cards[0]); //Add card to hand. Always draw from top of deck
        deck.cards.erase(deck.cards.begin()); //Remove card from deck
    }

    bool canDrawCards(const std::vector<Card>& hand)
    {
        int maxNumOfCards = 5;
        if (hand.size() < maxNumOfCards) //If hand is less than 5 cards
        {
            return true;
        }
        else //If hand is 5 or more cards
        {
            std::cout << "Unable to draw cards. Hand is full. "  << "Max: " << maxNumOfCards << std::endl;
            return false;
        }
    }

    Deck* initializeDeck(GridPos gridPos, Size size, Level& currentLevel)
    {
        Deck* newDeck = new Deck;

        if (!newDeck)
        {
            std::cout << "Error: Cannot create new deck" << std::endl;
            return nullptr;
        }

        newDeck->deckObj = new CardObject(gridPos, "player", { 100,100 });
        currentLevel.occupyTile(gridPos, newDeck->deckObj);
        return newDeck;

    }

    void deleteDeck(Deck* deckPtr)
    {
        delete deckPtr->deckObj;
        delete deckPtr;
        deckPtr = nullptr;
    }

   
}
