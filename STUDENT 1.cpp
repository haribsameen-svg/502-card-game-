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
	
	// Set the console text and background colors using Windows color numbers 0-15.
    void setColor(int textColor, int bgColor) 
	{
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
        SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
    }
    
	void createDeck(int Deck[], int &deckSize);    //Function # 1 Prototype
	int getCardPoints(int card);                   //Function # 6 Prototype
	void shuffleDeck(int deck[], int deckSize);    //Function # 2 Prototype
	int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);    //Function #3 Prototype
	bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #4 Prototype
	void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit); //Function #5 Prototype  
	int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #7 Prototype
	int chooseComputerSuit(int hand[], int handSize);  //Function #8 Prototype
	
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
		deckSize -= 1;                                //Size after drawing a card
		return deck[deckSize];	
	}
	
	            //Function # 4 ; isLegalCard
	bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
	{
		int top_v = getValue(topCard);
		int top_s = getSuit(topCard);
		int card_v = getValue(card);
		int card_s = getSuit(card);
		if(pendingDraw > 0)
		{
			if(top_v == ACE)
			{
				return card_v == ACE;
			}
			else
			{
				return card_v == TWO;
			}
		}
		if(pendingSkip)
		{
			return card_v == EIGHT;
		}
		if(demandSuit != NO_DEMAND)
		{
			return (card_s == demandSuit) || (card_v == JACK) || (card == SEVEN_OF_HEARTS); 
		}
		return (card == SEVEN_OF_HEARTS || card_v == JACK || card_s == top_s || card_v == top_v);
	}
	
	            //Function # 8 ; chooseComputerSuit
	int chooseComputerSuit(int hand[], int handSize)
	{
		int suitsCardCount[4] = {0, 0, 0, 0};
		int s;
		for(int i=0 ; i<handSize ; i++)
		{
			s = getSuit(hand[i]);
			if(s>=0 && s<4)
			{
				suitsCardCount[s]++;
			}
		}
		int chosenSuit = 0;
		int max = suitsCardCount[0];
		for(s=1 ; s<4 ; s++)
		{
			if(suitsCardCount[s] > max)
			{
				max = suitsCardCount[s];
				chosenSuit = s; 
			}
		}
		return chosenSuit;
	}
	
	                //Function # 7 ; chooseComputerCard
	int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
	{
		int playCard = 0;
		int playCardPoints = -1;
		for(int i=0 ; i<handSize ; i++)
		{
			int card = hand[i];
			if(!isLegalCard(card, topCard, demandSuit, pendingDraw, pendingSkip)) 
			{
				continue;
			}
			if(card == SEVEN_OF_HEARTS)
			{
				return i+1;
			}
			int points = getCardPoints(card);
			if(points > playCardPoints)
			{
				playCardPoints = points;
				playCard = i+1;
			}
		}
		return playCard;
	}
	
	                 //Function # 5 ; applyCardEffect
	void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit)
{
    demandSuit = NO_DEMAND;
    int cardValue = getValue(card);
    if (cardValue == TWO)
    {
        pendingDraw += 2;
        pendingSkip = false;
    }
    else if (card == ACE_OF_SPADES)
    {
        pendingDraw = 5;
        pendingSkip = false;
    }
    else if (cardValue == ACE && pendingDraw > 0)
    {
        pendingDraw = 5;
        pendingSkip = false;
    }
    else if (cardValue == EIGHT)
    {
        pendingDraw = 0;
        pendingSkip = true;
    }
    else if (cardValue == JACK)
    {
        pendingDraw = 0;
        pendingSkip = false;
        demandSuit = chosenSuit;
    }
    else
    {
        pendingDraw = 0;
        pendingSkip = false;
    }
}
