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
	void shuffleDeck(int deck[], int deckSize);    //Function # 2 Prototype
	int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);    //Function #3 Prototype
	bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #4 Prototype
	void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit); //Function #5 Prototype  
	int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #7 Prototype
	
	// main() starts from here ;
int main()
{
	srand(time(0));
    int deckSize = 0;

int h1[] = {42, 25, 36, 4};
    cout << "Test 1: " << chooseComputerCard(h1, 4, 47, NO_DEMAND, 0, false) << " (expect 3)" << endl;

    // Test 2: 7H beats everything. Hand: 4C, JD, 7H
    int h2[] = {42, 36, 19};
    cout << "Test 2: " << chooseComputerCard(h2, 3, 47, NO_DEMAND, 0, false) << " (expect 3)" << endl;

    // Test 3: nothing legal. Hand: KH, 5S
    int h3[] = {25, 4};
    cout << "Test 3: " << chooseComputerCard(h3, 2, 47, NO_DEMAND, 0, false) << " (expect 0)" << endl;

    // Test 4: 2-penalty waiting on top card 2D. Hand: JD, 2S, 5C -> only 2S legal
    int h4[] = {36, 1, 43};
    cout << "Test 4: " << chooseComputerCard(h4, 3, 27, NO_DEMAND, 2, false) << " (expect 2)" << endl;

    // Test 5: tie in points. Top 9C. Hand: 4C (5 pts), 9H (5 pts) -> earlier card kept
    int h5[] = {42, 21};
    cout << "Test 5: " << chooseComputerCard(h5, 2, 47, NO_DEMAND, 0, false) << " (expect 1)" << endl;

    // Test 6: empty hand
    int h6[] = {0};
    cout << "Test 6: " << chooseComputerCard(h6, 0, 47, NO_DEMAND, 0, false) << " (expect 0)" << endl;

    // Test 7: skip waiting on top card 8S. Hand: 4C, 8S, JD -> only an 8 is legal
    int h7[] = {42, 7, 36};
    cout << "Test 7: " << chooseComputerCard(h7, 3, 7, NO_DEMAND, 0, true) << " (expect 2)" << endl;

    // Test 8: Jack demand for Hearts. Top JD. Hand: 4C, KH -> only KH legal
    int h8[] = {42, 25};
    cout << "Test 8: " << chooseComputerCard(h8, 2, 36, HEARTS, 0, false) << " (expect 2)" << endl;

    // Test 9: 7H must NOT be chosen while a penalty is waiting. Top 2D, penalty 2. Hand: 7H, 2S
    int h9[] = {19, 1};
    cout << "Test 9: " << chooseComputerCard(h9, 2, 27, NO_DEMAND, 2, false) << " (expect 2)" << endl;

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
			else if(top_v == TWO)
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
		int max = getValue(SPADES);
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
	
