#include<iostream>
#include <windows.h> // Provides Windows console color controls.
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
// Set the console text and background colors using Windows color numbers 0-15.
void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
}
// Clear the console window using the Windows CLS command.
void clearScreen() {
    system("CLS");
}
int getSuit(int card);
// Return the value of a card: 0 = Ace, 1 = Two ... 12 = King
int getValue(int card);


//helper functions.
bool checkName(string name); //helper funciton
//Player 2 functions (used by the main game)

// Read a number between low and high (ask again if wrong)
int readChoice(int low, int high);
// Show the rules of the game
void showInstructions();
// Read the names and colours of both players
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);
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
    setColor(LIGHT_RED, BLACK);
    cout<<"1."  ;
    setColor(WHITE, BLACK);
    cout<< " Start Game"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"2."  ;
    setColor(WHITE, BLACK);
    cout<< " Show Instructions"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"3."  ;
    setColor(WHITE, BLACK);
    cout<< " View Leaderboard"<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"4."  ;
    setColor(WHITE, BLACK);
    cout<< " Exit"<<endl;
    cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl<<endl;
    choice = readChoice(1, 4);

    switch(choice){
        case 1:
        int game_choice;
        clearScreen();
        // Start the game
        cout<<setw(30)<<"START NEW GAME"<<endl;
        cout<<setw(47)<<setfill('-')<<"-"<<setfill(' ')<<endl;
        setColor(LIGHT_RED, BLACK);
        cout<<"1. ";
        setColor(WHITE, BLACK);
        cout<<" Vs Player   (2 people share this computer)"<<endl;
        setColor(LIGHT_RED, BLACK);
        cout<<"2. ";
        setColor(WHITE, BLACK);
        cout<<" Vs Computer (you against the computer)"<<endl<<endl;
        game_choice = readChoice(1, 2);
        cout<<endl;

        break;





        case 2:
        showInstructions();
        break;
        default:
        cout<<"wrong just for testing";
        break;
    }


return 0; }

//1st read Choice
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
                int ones;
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
//2nd Show instructions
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
//3rd Function showScoreboard 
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

//Set up Players
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer){
    /*const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14,*/
    int colorValues[4] = {9, 11, 13, 14};
for(int i = 0; i<2; i++){
    if(vsComputer && i==1){
        names[i] = "Computer";
        isComputer[i] = true;
        // Computer's color is the first one that user does not choose that is from blue to yellow
        for(int j=colorValues[0]; j<=colorValues[3]; j++){
            bool colorTaken = false;
            for(int k=0; k<i; k++){
                if(colors[k] == j){
                    colorTaken = true;
                    break;
                }
            }
            if(!colorTaken){
                colors[i] = j;
                break;
            }
        }
        setColor(GREY, BLACK);
        cout<<"Player 2 is set as Computer."<<endl;
        setColor(WHITE, BLACK);
        continue;
    }
    else{
        isComputer[i] = false;
    }
    cout<<"Enter name for Player "<<i+1<<" (one word): ";
    bool validName = true;
    do{
        validName = true; // to reuse the loop if name is invalid
        getline(cin, names[i]);
        if(names[i].length() == 0){
            validName = false;
            cout<<"Name cannot be empty. Please enter a valid name: ";
            continue;
        }
        string copyname = names[i];
        for(int k=0; k<copyname.length(); k++){
        if(copyname[k] == ' ') {
            validName = false;
            cout<<"Name cannot contain spaces. Please enter a valid name: ";
            continue;
        }
    }
    
    }while(!validName);
    //if name is empty or has spaces, ask again
    
    // string colorChoices[4] = {"BLUE", "CYAN", "MAGENTA", "YELLOW"};
    cout<<"Choose a colour for "<<names[i]<<":"<<endl;
    setColor(BLUE, BLACK);
    cout<<"1. Blue  "; 
    setColor(CYAN, BLACK);
    cout<<"2. Cyan  ";
    setColor(MAGENTA, BLACK);
    cout<<"3. Magenta  ";
    setColor(YELLOW, BLACK);
    cout<<"4. Yellow  "<<endl;
    setColor(WHITE, BLACK);
    int color_choice = readChoice(1, 4);
    cout<<endl;
    colors[i] = colorValues[color_choice - 1];
} 

}
//helper funcitons 
//1
bool checkName(string name){
//no space and no empty name is only correct.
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