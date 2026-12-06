// ===================== 1. INCLUDES =====================
#include <iostream>
#include <iomanip>    
#include <string>
#include <fstream>    
#ifdef _WIN32
#include <windows.h>  
#endif
#include <cstdlib>    
#include <ctime>
#include <cmath>
using namespace std;

// ===================== 2. GLOBAL CONSTANTS =====================

const int PLAYERS = 2; // the game always has 2 players
const int DECK_SIZE = 52; // cards in one deck
const int START_CARDS = 7; // cards dealt to each player
const int MAX_HAND = 52; // the most cards one hand can hold
const int LIMIT = 502; // 502 or more loses the game
const int MAX_SCORES = 10; // records kept in highscores.txt
const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3; // suits
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10; // values
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19; // special cards
const int NO_DEMAND = -1; // no Jack demand is waiting
const int DRAW = 0; // 0 = draw / accept a penalty or skip
// Console colours (same numbers as the Card Printing example)
const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;

// ===================== 3. COMMON FUNCTIONS =====================
// Change the text and background colour of the console
// Set the console text and background colors using Windows color numbers 0-15.
#ifdef _WIN32
void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
}
// Clear the console window using the Windows CLS command.
void clearScreen() {
    system("CLS");
}
#else
// Linux/macOS: the same colour numbers using terminal (ANSI) codes.
void setColor(int textColor, int bgColor) {
    int ansi[8] = {0, 4, 2, 6, 1, 5, 3, 7};
    int code;
    if (textColor >= 8) {
        code = 90 + ansi[textColor - 8];
    }
    else {
        code = 30 + ansi[textColor];
    }
    (void)bgColor; // background is always black in this game
    cout << "\033[" << code << "m";
}
void clearScreen() {
    cout << "\033[2J\033[H";
}
#endif
// Each card is an integer from 0 to 51: suit * 13 + value.
int getSuit(int card) {
    return card / 13;
}

// Values run from 0 (Ace) to 12 (King); 9 represents a 10.
int getValue(int card) {
    return card % 13;
}


// ===================== 4. PROTOTYPES =====================

// --- Student 2 helper functions ---
bool checkName(string name);
string suitName(int suit);

//Common helper functions 
void printPadding(int card);
void printSuit(int card);
void printValue(int card);

//Common functions for main() and playGame()
void printStartGame();
void printMenu();
void playGame(bool vsComputer);

// --- Student 1 functions ---
void createDeck(int Deck[], int &deckSize);    //Function # 1 Prototype
void shuffleDeck(int deck[], int deckSize);    //Function # 2 Prototype
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);    //Function #3 Prototype
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #4 Prototype
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit); //Function #5 Prototype  
int getCardPoints(int card);                   //Function # 6 Prototype
int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); //Function #7 Prototype
int chooseComputerSuit(int hand[], int handSize); //Function #8 Prototype

// --- Student 2 functions ---
int readChoice(int low, int high);
void showInstructions();
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer);
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit);
void printHand(int hand[], int handSize, bool legal[]);
void showLeaderboard();
void saveWinner(string winnerName, int winnerScore);


// ===================== (HELPER FUNCTIONS Protoypes For playGame) =====================

void addCardToHand(int hand[], int &handSize, int card);
int removeCardFromHand(int hand[], int &handSize, int pos);
int readMoveChoice(int hand[], int handSize, bool legal[], int topCard);
int chooseSuitMenu(bool isComp, int hand[], int handSize);


// ===================== MAIN =====================

int main() {
    
 srand(time(0));

    int choice = 0;
    do {
        printMenu();
        choice = readChoice(1, 4);
        switch(choice){
            case 1:{
                printStartGame();
                int mode = readChoice(1, 2);
                bool vsComputer = (mode ==  2);
                playGame(vsComputer);
            }
            break;

            case 2:{
                showInstructions();
            }
            break;

            case 3:{
                showLeaderboard();
            }
            break;

            case 4:{
                cout<<"Game Exited! Successfully. ";
            }
            break;
        }
    } while (choice != 4);

 
    
    return 0;
}
// ===================== (HELPER FUNCTIONS FOR playGame) =====================

void addCardToHand(int hand[], int &handSize, int card) {
    if(card!=-1){
        hand[handSize] = card;
        handSize++;
    }
}

int removeCardFromHand(int hand[], int &handSize, int pos) {
    int index = pos - 1; 
    int card = hand[index];
    for (int i = index; i < handSize - 1; i++) {
        hand[i] = hand[i + 1];
    }
    handSize--;
    return card;
}

int readMoveChoice(int hand[], int handSize, bool legal[], int topCard) {

    while (true) {                   
        cout<<"Choose a card (1-"<<handSize<<") or 0 to draw."<<endl;
        int pos = readChoice(0, handSize);   
        if (pos == 0) {    
            //they choose to draw?
            return 0 ;
        }
        if (legal[pos - 1] == 1) {                         
            return pos ;
        }
        else{
            setColor(LIGHT_RED, BLACK);
            cout<<"You cannot play ";
            printValue(hand[pos - 1]);
            printSuit(hand[pos - 1]);
            cout<<" on ";
            printValue(topCard);       
            printSuit(topCard);
            cout<<". Choose again."<<endl;
            setColor(WHITE, BLACK);
            continue;
        }
    }
}

int chooseSuitMenu(bool isComp, int hand[], int handSize) {
    if (isComp) {
        return chooseComputerSuit(hand, handSize);
    }
    setColor(YELLOW, BLACK);
    cout<<"Choose suit: 0=Spades, 1=Hearts, 2=Diamonds, 3=Clubs -> ";
    setColor(WHITE, BLACK);
    int choice = readChoice(0, 3);
    return choice;
}

// ===================== COMMON FUNCTIONS =====================
void playGame(bool vsComputer) {
    
    string names[PLAYERS];
    int colors[PLAYERS];
    bool isComputer[PLAYERS] = {false, false};
    setupPlayers(names, colors, isComputer, vsComputer);
    
    int totals[PLAYERS] = {0, 0};
    int deck[DECK_SIZE];
    int deckSize = 0;
    int discardPile[DECK_SIZE];
    int discardSize = 0;

    int hands[PLAYERS][MAX_HAND];
    int handSize[PLAYERS] = {0, 0};

    int roundNumber = 0;
    int pendingDraw = 0;
    bool pendingSkip = false;
    int demandSuit = NO_DEMAND;

    int startingPlayer = 0;
    bool gameOver = false;
    int lastWinner = 0;
    while (!gameOver) {
        roundNumber++;
        createDeck(deck, deckSize);
        shuffleDeck(deck, deckSize);
        discardSize = 0;
        pendingDraw = 0;
        pendingSkip = false;
        demandSuit = NO_DEMAND;

        for (int p = 0; p < PLAYERS; p++) {
            handSize[p] = 0;    //empty both player hands
        }
        //deal 7 rounds, each round 1 card to each player 
        for (int i = 0; i < START_CARDS; i++) {
            for (int j = 0; j < PLAYERS; j++) {
                int card = drawCard(deck, deckSize, discardPile, discardSize);
                addCardToHand(hands[j], handSize[j], card);
            }
        }

        int firstDiscard = drawCard(deck, deckSize, discardPile, discardSize);
        if (firstDiscard != -1) {
            discardPile[discardSize++] = firstDiscard;
        }

        int currentPlayer = startingPlayer;
        int roundWinner = -1;
        // starting card effect 
        if (firstDiscard == SEVEN_OF_HEARTS) { 
            if (totals[0] < totals[1]){
                roundWinner = 0;
            }   
            else if (totals[1] < totals[0]){
                roundWinner = 1;
            }
            else{
            roundWinner = currentPlayer;   
            }   
        }
        else if (getValue(firstDiscard) == JACK) {    
            demandSuit = chooseSuitMenu(isComputer[startingPlayer], hands[startingPlayer], handSize[startingPlayer]);
            currentPlayer = (startingPlayer + 1) % PLAYERS;                       
        }
        else {
            applyCardEffect(firstDiscard, NO_DEMAND, pendingDraw, pendingSkip, demandSuit);   
        }

        while (roundWinner == -1) {
            int topCard = discardPile[discardSize - 1];
            bool legal[MAX_HAND];
            int legalCount = 0;
            for (int i = 0; i < handSize[currentPlayer]; i++) {
                legal[i] = isLegalCard(hands[currentPlayer][i], topCard, demandSuit, pendingDraw, pendingSkip);
                if (legal[i]) legalCount++;
            }
            // autoskip, an 8 is waiting and other player has no 8
            if ( pendingSkip == 1 && legalCount == 0) {
                cout << names[currentPlayer] << " is skipped." << endl;   
                pendingSkip = 0;   
                string skip_enter;
                cout << "(Press Enter to continue...)" << endl;
                getline(cin, skip_enter);
                currentPlayer =(currentPlayer + 1) % PLAYERS;                    
                continue;                                  
            }

            if(!vsComputer){
                cout<<endl;
                setColor(YELLOW, BLACK);
                cout<<setfill('=')<<setw(45)<<""<<setfill(' ')<<endl;
                cout<<"        Pass the computer to "<<names[currentPlayer]<<endl;
                cout<<"   "<<names[currentPlayer]<<", press Enter when you are ready..."<<endl;
                cout<<setfill('=')<<setw(45)<<""<<setfill(' ')<<endl;
                setColor(WHITE, BLACK);
                string garbage;
                getline(cin, garbage);
            }
            if (!isComputer[currentPlayer]) {
                clearScreen();
                showScoreboard(names, colors, totals, handSize, roundNumber, currentPlayer);
                showTopCard(topCard, deckSize, pendingDraw, pendingSkip, demandSuit);
               cout<<names[currentPlayer]<< "'s hand  (green = can play, grey = cannot play)"<<endl;
                printHand(hands[currentPlayer], handSize[currentPlayer], legal);
            }

            int move = 0;
            if (isComputer[currentPlayer]) {
                move = chooseComputerCard(hands[currentPlayer], handSize[currentPlayer], topCard, demandSuit, pendingDraw, pendingSkip);
            } else {
                move = readMoveChoice(hands[currentPlayer], handSize[currentPlayer], legal, topCard);
            }

            if (move == 0) {
                if (!vsComputer) {
                    clearScreen(); // hide this hand before passing
                }
                if (pendingSkip) {
                    cout << names[currentPlayer] << " is skipped!" << endl;
                    pendingSkip = false;
                } else if (pendingDraw > 0) {
                    int toDraw = pendingDraw;
                    for (int d = 0; d < toDraw; d++) {
                        int c = drawCard(deck, deckSize, discardPile, discardSize);
                        if (c == -1) break;
                        addCardToHand(hands[currentPlayer], handSize[currentPlayer], c);
                    }
                    cout << names[currentPlayer] << " draws " << toDraw << " penalty cards." << endl;
                    pendingDraw = 0;
                } else {
                    int c = drawCard(deck, deckSize, discardPile, discardSize);
                    if (c != -1) {
                        addCardToHand(hands[currentPlayer], handSize[currentPlayer], c);
                        cout << names[currentPlayer] << " draws a card." << endl;
                    } else {
                        cout << "No cards left to draw." << endl;
                    }
                }
                string play;
                if (isComputer[currentPlayer]) {
                    cout << "(Press Enter to continue...)" << endl;
                    getline(cin, play);
                }
                currentPlayer = (currentPlayer + 1) % PLAYERS;
            } else {

                int playedCard = removeCardFromHand(hands[currentPlayer], handSize[currentPlayer], move);
                discardPile[discardSize++] = playedCard;

                int chosenSuit = NO_DEMAND;
                if (getValue(playedCard) == JACK) {
                    chosenSuit = chooseSuitMenu(isComputer[currentPlayer], hands[currentPlayer], handSize[currentPlayer]);
                }

                applyCardEffect(playedCard, chosenSuit, pendingDraw, pendingSkip, demandSuit);

                if (!vsComputer) {
                    clearScreen(); // hide this hand before passing
                }
                cout<<names[currentPlayer]<<" played ";
                printValue(playedCard);
                printSuit(playedCard);
                cout<<"."<<endl; 
                if (getValue(playedCard) == JACK) {
                    cout << "Demanded suit: " << suitName(demandSuit) << " ";
                    cout << endl;
                }
                if (playedCard == SEVEN_OF_HEARTS || handSize[currentPlayer] == 0) {
                    if (pendingDraw > 0) {
                        int other = (currentPlayer + 1) % PLAYERS;
                        for (int d = 0; d < pendingDraw; d++) {
                            int c = drawCard(deck, deckSize, discardPile, discardSize);
                            addCardToHand(hands[other], handSize[other], c);
                        }
                        cout<<names[other]<<" draws "<<pendingDraw<<" cards."<< endl;
                        pendingDraw = 0;
                    }
                    roundWinner = currentPlayer;
                } 
                else {
                    string garbage;
                    if (isComputer[currentPlayer]) {
                        cout << "(Press Enter to continue...)" << endl;
                        getline(cin, garbage);
                    }
                    currentPlayer = (currentPlayer + 1) % PLAYERS;
                }
            }
        }

        clearScreen();
        setColor(YELLOW, BLACK);
        cout << "=== Round " << roundNumber << " Over! Winner: " << names[roundWinner] << " ===" << endl << endl;
        setColor(WHITE, BLACK);

        for (int p = 0; p < PLAYERS; p++) {
            int roundPts = 0;
            if (p != roundWinner) {
                for (int i = 0; i < handSize[p]; i++) {
                    roundPts += getCardPoints(hands[p][i]);
                }
            }
            totals[p] += roundPts;
            cout << names[p] << " round points: +" << roundPts << "  ->  Total: " << totals[p] << endl;
            if (totals[p] >= LIMIT) {
                gameOver = true;
            }
        }

        startingPlayer = roundWinner;
        lastWinner = roundWinner;
        string abcdefg; // as a garbage
        cout << endl << "(Press Enter to continue...)" << endl;
        getline(cin, abcdefg);
    }

    clearScreen();
    setColor(LIGHT_GREEN, BLACK);
    cout << setfill('=') << setw(46) << "" << setfill(' ') << endl;
    cout << "GAME OVER" << endl;
    cout << setfill('=') << setw(46) << "" << setfill(' ') << endl;
    setColor(WHITE, BLACK);

    int gamewinner = lastWinner;
    int gameLoser = 0;
    if(gamewinner == 0){
        gameLoser = 1;
    }
    else{
        gameLoser = 0;
    }


    cout << "Winner: " << names[gamewinner] << " with " << totals[gamewinner] << " points!" << endl;
    cout << names[gameLoser] << " reached " << totals[gameLoser] << " points (Limit: " << LIMIT << ")." << endl;
    if(!isComputer[gamewinner]){
        saveWinner(names[gamewinner], totals[gamewinner]);
        cout<<endl<<"Score saved to highscores.txt!"<<endl;
    }
    else{
        cout<<"The Computer won, so the leaderboard is not changed."<<endl;
    }
    string enter;
    cout<<"(Press Enter to return to the Main Menu...)"<<endl;
    getline(cin, enter);
}


// ===================== FUNCTIONS =====================
// ---------- Student 2 Helpers ----------
bool checkName(string name){
bool isname = 0;
for(int i=0;  i<name.length(); i++){
    if(name[i] == ' '){
        isname = 0;
        break;
    }
    else{
        isname = 1;
    }
}
return isname;   
}

string suitName(int suit){
if(suit == SPADES){
    return "Spade";
}
else if(suit == HEARTS){
    return "Heart";
}
else if(suit == DIAMONDS){
    return "Diamond";
}
else if(suit == CLUBS){
    return "Club";
}
else{
    return "Unknown";
}
}

// ------------ Common Helpers ------------
void printMenu(){
    clearScreen();
    setColor(WHITE, BLACK);
    cout<<setw(47)<<setfill('=')<<"="<<setfill(' ')<<endl;
    cout<<setw(37)<<"WELCOME TO 502 CARD GAME"<<endl;
    cout<<setw(47)<<setfill('=')<<"="<<setfill(' ')<<endl;
    cout<<endl<<setw(29)<<"MAIN MENU"<<endl;
    cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"1."  ;
    setColor(WHITE, BLACK);
    cout<< " Start New Game"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"2."  ;
    setColor(WHITE, BLACK);
    cout<< " Instructions"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"3."  ;
    setColor(WHITE, BLACK);
    cout<< " View Leaderboard"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"4."  ;
    setColor(WHITE, BLACK);
    cout<< " Exit"<<endl;
    cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl<<endl;
    cout<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;
    cout<<endl;

}
void printStartGame() {
    clearScreen();
    setColor(WHITE, BLACK);
    cout<<endl;
    cout<<setw(30)<<"START NEW GAME"<<endl;
    cout<<setfill('-')<<setw(46)<<""<<setfill(' ')<<endl;

    setColor(LIGHT_RED, BLACK);
    cout<<setw(3)<<1<<".";
    setColor(WHITE, BLACK);
    cout<<"  Vs Player    (2 people share this computer)"<<endl;


    setColor(LIGHT_RED, BLACK);
    cout<<setw(3)<<2<<".";
    setColor(WHITE, BLACK);
    cout<<"  Vs Computer  (you against the computer)"<<endl;

    cout<<endl;
}


void printValue(int card) {
    int value = getValue(card);

    if (value == 0)
        cout << "A"; // Value 0 represents an Ace.
    else if (value == 10)
        cout << "J"; // Value 10 represents a Jack.
    else if (value == 11)
        cout << "Q"; // Value 11 represents a Queen.
    else if (value == 12)
        cout << "K"; // Value 12 represents a King.
    else
        cout << value + 1; // Number cards are stored one lower than their face.
}
void printSuit(int card) {
    int suit = getSuit(card);

    if (suit == SPADES)
        cout << "S";
    else if (suit == HEARTS)
        cout << "H";
    else if (suit == DIAMONDS)
        cout << "D";
    else
        cout << "C"; // The remaining suit is Clubs.

    // If the symbols do not display, use S, H, D, and C instead.
}
void printPadding(int card) {
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}

// ---------- Student 1 functions ----------


    //Function # 1 ; createDeck
    void createDeck(int deck[], int &deckSize)    
    {
    	for(int i=0 ; i<DECK_SIZE ; i++)
    	{
    		deck[i] = i;
		}
		deckSize = DECK_SIZE;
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

// ---------- Student 2 functions ----------
//1st readChoice
int readChoice(int low, int high)
{
    string choice;
    int numChoice;
    do
    {
        cout << "Enter your choice (" << low << "-" << high << "): ";
        getline(cin, choice);
        bool is_integer = 0;
        for(int i=0; i<choice.length(); i++){
             if(choice[i]<=57 && choice[i]>=48){
                is_integer = 1; 
                continue;
                }
            else{
             is_integer = 0;
             break;
            }     
        }       
        if ((is_integer == 0 )){
            cout << "Invalid input. Please enter a number between " << low << " and " << high << "." << endl;
        }
        else{
            if (choice.length() == 1){
                numChoice = choice[0] - '0';
            }
            else if(choice.length() == 2){
                int ones = 0;
                ones = static_cast<int>(choice[1]);
                int one_ch = ones - '0';
                numChoice = choice[0] - '0';
                numChoice = numChoice * 10 + one_ch ;
            }
            else{
                cout << "Invalid choice. Please enter a number between " << low << " and " << high << "." << endl;
                continue;
            }
            if (numChoice < low || numChoice > high)
            {
                cout << "Invalid choice. Please enter a number between " << low << " and " << high << "." << endl;
                continue;
            }
            return numChoice;
        }   
    } while (true);
}

//2nd showInstructions
void showInstructions(){
    clearScreen();
cout<<setw(45)<<setfill('-')<<"-"<<setfill(' ')<<endl;
cout<<setw(29)<<"INSTRUCTIONS"<<endl;
cout<<setw(45)<<setfill('-')<<"-"<<setfill(' ')<<endl;

setColor(LIGHT_RED, BLACK);   
cout<<"1. ";              
setColor(WHITE, BLACK);       
cout<< "Each player gets 7 cards. Empty your hand to win. "<<endl; 
setColor(LIGHT_RED, BLACK);   
cout<<"2. ";              
setColor(WHITE, BLACK);       
cout<<"Match the top card by suit or value, or press 0 to draw."<<endl; 
setColor(LIGHT_RED, BLACK);   
cout<<"3. ";              
setColor(WHITE, BLACK);       
cout<<"J  : play on any card and choose the next suit."<<endl; 
setColor(LIGHT_RED, BLACK);   
cout<<"4. ";              
setColor(WHITE, BLACK);       
cout<<"2  : next player draws 2 (answer with a 2)."<<endl;  
setColor(LIGHT_RED, BLACK);   
cout<<"5. ";              
setColor(WHITE, BLACK);       
cout<<"A"<<"S"<<" : next player draws 5 (answer with any Ace)."<<endl;  
setColor(LIGHT_RED, BLACK);   
cout<<"6. ";              
setColor(WHITE, BLACK);       
cout<<"8  : next player is skipped (answer with an 8)."<<endl;  
setColor(LIGHT_RED, BLACK);   
cout<<"7. ";              
setColor(WHITE, BLACK);       
cout<<"7";
setColor(LIGHT_RED, BLACK);
cout<<"H";
setColor(WHITE, BLACK);
cout<<" : play it and you win the round at once!"<<endl;
setColor(LIGHT_RED, BLACK);   
cout<<"8. ";              
setColor(WHITE, BLACK);       
cout<<"Cards left in your hand are added to your total."<<endl;   
cout<<"9. Reach 502 points and you lose the game."<< endl;

cout<<setw(45)<<setfill('-')<< "-"<<setfill(' ')<<endl;
cout<<"(Press Enter to return to the Main Menu...)";
string enter;
getline(cin, enter);
}
//3rd setupPlayers
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer) {
    int colorValues[4] = {BLUE, CYAN, MAGENTA, YELLOW};
    for(int i = 0; i<PLAYERS; i++){
        if(vsComputer == 1 && i == 1){
            names[1] = "Computer";
            isComputer[1] = true;
            if(colors[0] != BLUE){
                colors[1] = BLUE;
            }
            else{
                colors[1] = CYAN;
            }
            continue;     
        }
    cout<<endl;
    cout<<"Enter name for Player "<<i+1<<" (one word): ";
    bool validName = 0;
    do{
        getline(cin, names[i]);
        validName = checkName(names[i]);
        if(validName == 0){  
            setColor(LIGHT_RED, BLACK);   
            cout<<"Name is Invalid. Please enter again: ";
            setColor(WHITE, BLACK);  
            validName = 0;
        }
        //check for copy
        else if(i==1 && names[0] == names[1]){
            setColor(LIGHT_RED, BLACK);   
            cout<<"That name is already taken. ";
            setColor(WHITE, BLACK);  
            cout<<"Enter a different name: ";
            validName = 0;
            
        }
        else if(vsComputer == 1 && i == 0 && names[0] == "Computer"){
             setColor(LIGHT_RED, BLACK);   
            cout<<"That name is already taken. ";
            setColor(WHITE, BLACK);  
            cout<<"Enter a different name: ";
            validName = 0;
        }
    }while(!validName);
    
    cout<<"Choose a colour for "<<names[i]<<":"<<endl;
    if(i == 0){
        setColor(BLUE, BLACK);
        cout<<"1. Blue   "; 
        setColor(CYAN, BLACK);
        cout<<"2. Cyan   ";
        setColor(MAGENTA, BLACK);
        cout<<"3. Magenta   ";
        setColor(YELLOW, BLACK);
        cout<<"4. Yellow   "<<endl;
        setColor(WHITE, BLACK);
    }
    else{ 
        if(colors[0] == BLUE){
            setColor(GREY, BLACK);
            cout<<"1. Blue (taken)   ";         
        }
        else{
            setColor(BLUE, BLACK);
            cout<<"1. Blue   ";
        }
        if(colors[0] == CYAN){
        setColor(GREY, BLACK);
        cout<<"2. Cyan (taken)   ";         
    }
    else{
        setColor(CYAN, BLACK);
        cout<<"2. Cyan   ";
    }
    if(colors[0] == MAGENTA){
        setColor(GREY, BLACK);
        cout<<"3. Magenta (taken)   ";         
    }
    else{
        setColor(MAGENTA, BLACK);
        cout<<"3. Magenta   ";
    }
    if(colors[0] == YELLOW){
        setColor(GREY, BLACK);
        cout<<"4. Yellow (taken)   ";         
    }
    else{
        setColor(YELLOW, BLACK);
        cout<<"4. Yellow   ";
    }
    setColor(WHITE, BLACK);  
    cout<<endl;
}
do{
    int color_choice = readChoice(1, 4);
    color_choice -= 1; // to follow index of color values (0-3)
    if(i == 1 && colors[0] == colorValues[color_choice]){
        setColor(LIGHT_RED, BLACK);   
        cout<<"That colour is already taken. ";
        setColor(WHITE, BLACK);  
    }
    colors[i] = colorValues[color_choice];
}while(i == 1 && colors[0] == colors[1]);    
isComputer[i] = false;
} 
cout<<endl;
string gar;
cout<<"Players ready: ";
setColor(colors[0], BLACK);
cout<<names[0];
setColor(WHITE, BLACK);  
cout<<" vs ";
setColor(colors[1], BLACK);
cout<<names[1];
setColor(WHITE, BLACK); 
cout<<". Press Enter to deal...";
getline(cin, gar);
} 



//4th showScoreboard
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer){
cout<<setfill('=')<<setw(50)<<"="<<setfill(' ')<<endl;
cout<<setw(16)<<"502 CARD GAME"<<setw(31)<<"ROUND "<<roundNumber<<endl;
cout<<setfill('=')<<setw(50)<<"="<<setfill(' ')<<endl;
cout<<"   "<<left<<setw(15)<<"Player"<<right<<setw(6)<<"Total"<<setw(14)<<"Cards in hand"<<endl;
for(int i=0; i<PLAYERS; i++){
    setColor(colors[i], BLACK);   
    if(currentPlayer == i) cout<<">> ";
    else cout<<"   ";
    cout<<left<<setw(15)<<names[i]<<right;
    setColor(WHITE, BLACK); 
    cout<<setw(6)<<totals[i]<<setw(14)<<handSize[i]<<endl;
}
cout<<setfill('-')<<setw(50)<<"-"<<setfill(' ')<<endl;
}
//5th showTopCard
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit) {
    cout<<"Draw pile: "<<deckSize<<" cards"<<setw(8)<<" "<<"Top card:"<<endl;
    cout<<setw(32)<<" "<<"+-----+"<<endl;
    cout<<setw(32)<<" "<<"| ";
    printValue(topCard);
    if(getSuit(topCard) == HEARTS || getSuit(topCard) == DIAMONDS) setColor(LIGHT_RED, BLACK);
    printSuit(topCard);
    setColor(WHITE, BLACK);
    printPadding(topCard);
    cout<<endl;
    cout<<setw(32)<<" "<<"+-----+"<<endl;
setColor(YELLOW,BLACK);
if(pendingDraw > 0){
    if(getValue(topCard) == TWO)
    cout<<"  PENALTY: Play a 2 to pass it on, or press 0 to draw "<<pendingDraw<<" cards.";
    else cout<<"  PENALTY: Play an Ace to pass it on, or press 0 to draw "<<pendingDraw<<" cards.";
}
else if(pendingSkip == 1){
cout<<"  SKIP: Play an 8 to pass it back, or press 0 to accept the skip.";
}
else if(demandSuit != NO_DEMAND){
    cout<<"  JACK DEMAND: Play a "<<suitName(demandSuit)<<", a Jack or 7H, or press 0 to draw.";
}
cout<<endl;
setColor(WHITE, BLACK);
cout<<endl;
}

//6th printHand
void printHand(int hand[], int handSize, bool legal[]) {
   for(int start = 0; start < handSize; start+=10 ){
int end;
end = start + 10;
if(end>handSize){
    end = handSize;
} 
for(int i=start; i<end; i++){
 if (legal[i] == 1) setColor(LIGHT_GREEN,BLACK);
 else setColor(GREY, BLACK);
 cout<<"+-----+";
 cout<<" ";
 setColor(WHITE, BLACK);
}
cout<<endl;
for(int i=start; i<end; i++){
 if (legal[i] == 1) setColor(LIGHT_GREEN,BLACK);
 else setColor(GREY, BLACK);
    cout<<"| ";
    printValue(hand[i]);
    if(getSuit(hand[i]) == HEARTS || getSuit(hand[i]) == DIAMONDS) setColor(LIGHT_RED, BLACK);
    printSuit(hand[i]);
    if (legal[i] == 1) setColor(LIGHT_GREEN,BLACK);
    else setColor(GREY, BLACK);
    printPadding(hand[i]);
    cout<<" ";
    setColor(WHITE, BLACK);
 }
 cout<<endl;
 for(int i=start; i<end; i++){
     if (legal[i] == 1) setColor(LIGHT_GREEN,BLACK);
     else setColor(GREY, BLACK);
     cout<<"+-----+";
     cout<<" ";
     setColor(WHITE, BLACK);
 }
 cout<<endl;
 for(int i=start; i<end; i++){
     cout<<"  ["<<i + 1<<"]";
     if(i + 1 >= 10) cout<<"  "; // just did it for good spacing.
     else
     cout<<"   ";
 }
 cout<<endl;
} 
   
}
//7th showLeaderboard
void showLeaderboard() {
    clearScreen();
    string name;
    int score, count = 0;
    ifstream file("highscores.txt");
    if(file.is_open() == 0){
        cout<<"No scores yet"<<endl;
    }
    else{
    cout<<setfill('=')<<setw(46)<<"="<<setfill(' ')<<endl;
    cout<<setw(41)<<"LEADERBOARD  (lowest total is best)"<<endl;
    cout<<setfill('=')<<setw(46)<<"="<<setfill(' ')<<endl;
    cout<<setw(6)<<"Rank"<<"   "<<left<<setw(16)<<"Name"<<right<<setw(7)<<"Score"<<endl;
    cout<<setw(6)<<"----"<<"   ----------------"<<"  -----"<<endl;
        while(file >> name >> score && count < MAX_SCORES){
        count++;
        cout<<setw(4)<<count<<"     "<<left<<setw(16)<<name<<right<<setw(7)<<score<<endl;
        }
    file.close();  
    if(count == 0){
        cout<<"No scores yet"<<endl;
    }  
    }
    string garbage;
cout<<endl<<"Press Enter to return to the main menu...";
getline(cin, garbage);
}
//8th saveWinner
void saveWinner(string winnerName, int winnerScore) {
    string names[MAX_SCORES + 1];
    int scores[MAX_SCORES + 1];
    int count = 0;
    ifstream file("highscores.txt");
    if(file.is_open() == 1){
        while(count < MAX_SCORES && file >> names[count] >> scores[count]){
            count++;
        } 
      file.close();  
    }
    
int position = 0;
for(int i=0; i<count ;i++){
    if(winnerScore > scores[i]){
        position++;
    }
}
for(int j=count ; j>position; j--){
    names[j] = names[j-1];
    scores[j] = scores[j-1];
}

    names[position] = winnerName;
    scores[position] = winnerScore;
    count++; // 1 more added.
    if(count>MAX_SCORES) count = MAX_SCORES;
    ofstream out("highscores.txt");
    for(int i=0; i<count; i++){
    out<<names[i]<<" "<<scores[i]<<endl;  
    }  
    out.close();
}