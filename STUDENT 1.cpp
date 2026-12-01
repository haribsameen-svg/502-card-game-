#include<iostream>
#include<windows.h>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;

	const int PLAYERS = 2;
	const int DECK_SIZE = 52;
	const int START_CARDS = 7;
	const int MAX_HAND = 52;
	const int LIMIT = 502;
	const int MAX_SCORES = 10;
    
    const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3; 
    const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10; 
    const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19; 
    const int NO_DEMAND = -1; 
    const int DRAW = 0;
    
    const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
    const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;
    
	int getSuit(int card)
	{
		return card/13;
	}
	
	int getValue(int card)
	{
		return card%13;
	}
	
	void createDeck(int Deck[], int &deckSize);    //Function # 1 Prototype
	int getCardPoints(int card);                   //Function # 6 Prototype
	void shuffleDeck(int deck[], int deckSize);    //Function # 3 Prototype
	int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);    //Function #3 Prototype
	bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);//Function #4 Prototype
	
	// main() starts from here ;
int main()
{
	srand(time(0));
    int deckSize = 0;
    

	return 0;
}
    // main() function has ended
    
                //Function # 1 ; createDeck
    void createDeck(int deck[], int &deckSize)    
    {
    	for(int i=0 ; i<DECK_SIZE ; i++)
    	{
    		deck[i] = i;
		}
		deckSize = DECK_SIZE;
	}
	
	            //Function # 6; getCardPoints
	int getCardPoints(int card)                    
	{
		int value = getValue(card);
		if (card == SEVEN_OF_HEARTS || card == ACE_OF_SPADES)
        return 100;
        else if (value==TWO || value == EIGHT || value==JACK)
        return 30;
        else if (value==ACE)
        return 20;
        else if (value==9 || value==11 || value==12)
        return 10;
        else
        return 5;
	}
	
	                //Function # 2 ; shuffleDeck
	void shuffleDeck(int deck[], int deckSize)         
	{
		for(int i = deckSize-1 ; i>0 ; i--)
		{
			int j = rand() % (i + 1);
			int temp = deck[i];
			deck[i] = deck[j];
			deck[j] = temp;
		}
	}
	
	                    //Function # 3 ; drawCard
	int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize)    
	{
		if(deckSize==0 && discardSize>1)
		{
			int topCard = discardPile[discardSize-1]; 
			for(int i=0 ; i<discardSize-1 ; i++)
			{
				deck[deckSize] = discardPile[i];
				deckSize++;
			}
			discardPile[0] = topCard;
			discardSize = 1;
            shuffleDeck(deck, deckSize);
		}
		if(deckSize==0)
		{
			return -1;
		}
		deckSize -= 1;
		return deck[deckSize];	
	}
	
	            //Function # 4 ; isLegalCard
	bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
	{
		if()
	}
	
