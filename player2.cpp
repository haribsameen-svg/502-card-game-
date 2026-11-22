#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdlib>
#include<ctime>
#include<string>
using namespace std;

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


// Change the text and background colour of the console
void setColor(int textColor, int bgColor);
// Clear the console screen
void clearScreen();
// Return the suit: 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
int getSuit(int card);
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card);

int main()
{

}