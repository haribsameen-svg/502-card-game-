#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdlib>
#include<ctime>
#include<string>
using namespace std;

//GLOBAL CONSTANTS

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

//COMMON FUNCTIONS (used by both players and the main game)

// Change the text and background colour of the console
void setColor(int textColor, int bgColor);
// Clear the console screen
void clearScreen();
// Return the suit: 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
int getSuit(int card);
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card);


//Player 2 functions (used by the main game)

// Read a number between low and high (ask again if wrong)
int readChoice(int low, int high);
// Show the rules of the game
void showInstructions();
// Read the names and colours of both players
void setupPlayers(string names[], int colors[],
bool isComputer[], bool vsComputer);
// Show the round number, totals and card counts
void showScoreboard(string names[], int
colors[], int totals[], int handSize[], int
roundNumber, int currentPlayer);
// Show the draw pile count, top card and waiting effects
void showTopCard(int topCard, int deckSize,
int pendingDraw, bool pendingSkip, int
demandSuit);
// Print the hand side by side (green = can play, grey = cannot)
void printHand(int hand[], int handSize, bool
legal[]);
// Read highscores.txt and show the top 10
void showLeaderboard();
// Add a winner to highscores.txt (sorted, top 10 only)
void saveWinner(string winnerName, int
winnerScore);

int main()
{
    int choice;
    cout<<setw(47)<<setfill('=')<<"="<<setfill(' ')<<endl;
    cout<<setw(37)<<"WELCOME TO 502 CARD GAME"<<endl;
    cout<<setw(47)<<setfill('=')<<"="<<setfill(' ')<<endl;
    cout<<endl<<setw(29)<<"MAIN MENU"<<endl;
    cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl;
    cout<<"1.  Start Game"<<endl;
    cout<<"2.  Show Instructions"<<endl;
    cout<<"3.  View Leaderboard"<<endl;
    cout<<"4.  Exit"<<endl;
    cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl<<endl;
    readChoice(1, 4);






return 0; }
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
                int tenth, ones;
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

