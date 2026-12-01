// ===================== 1. INCLUDES =====================
#include <iostream>
#include <iomanip>    
#include <string>
#include <fstream>    // file handling (leaderboard)
#include <windows.h>  // setColor
#include <cstdlib>    // system("CLS")
using namespace std;

// ===================== 2. GLOBAL CONSTANTS =====================
// Paste ALL constants from Section 4.2 of the project statement here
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

// ===================== 3. COMMON FUNCTIONS (given by sir) =====================
// Copy these 4 from "Card Printing - Windows.cpp" (full bodies, not just prototypes):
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
// Each card is an integer from 0 to 51: suit * 13 + value.
int getSuit(int card) {
    return card / 13;
}

// Values run from 0 (Ace) to 12 (King); 9 represents a 10.
int getValue(int card) {
    return card % 13;
}


// ===================== 4. PROTOTYPES =====================
// --- My helper functions ---
bool checkName(string name);
string suitName(int suit);
void printPadding(int card);
void printSuit(int card);
void printValue(int card);

// --- Student 2 functions (copy exactly from Section 6) ---
int readChoice(int low, int high);
void showInstructions();
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer);
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit);
void printHand(int hand[], int handSize, bool legal[]);
void showLeaderboard();
void saveWinner(string winnerName, int winnerScore);

// ===================== 5. MAIN (for testing only) =====================
int main() {
    // Make test data here and call ONE function at a time to test it.
    // Sir will replace this main with his own.

    //testing
    // saveWinner("Harib", 100); 
    // showLeaderboard();
    
    // showTopCard(22, 18, 0, false, NO_DEMAND);   

int hand[23];
bool legal[23];
for (int i = 0; i < 23; i++) {
    hand[i] = i;              // cards 0, 1, 2 ... (AS, 2S, 3S ...)
    legal[i] = (i % 2 == 0);  // every other card green
}
printHand(hand, 0, legal) ;   // ← change this number for each test
    
    return 0;
}

// ===================== 6. MY FUNCTIONS =====================
// ---------- Helpers ----------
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
else{
    return "Club";
}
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
    //{9, 11, 13, 14};
    int colorValues[4] = {BLUE, CYAN, MAGENTA, YELLOW};
    string colorNames[4] = {"Blue", "Cyan", "Magenta", "Yellow"};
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
        cout<<"That color is already taken. ";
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
    // your code
    cout<<"Draw pile: "<<deckSize<<" cards"<<setw(8)<<" "<<"Top card:"<<endl;
    cout<<setw(32)<<" "<<"+-----+"<<endl;
    cout<<setw(32)<<" "<<"| ";
    printValue(topCard);
    if(topCard / 13 == 1 || topCard / 13 == 2) setColor(LIGHT_RED, BLACK);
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
    if(hand[i] / 13 == HEARTS || hand[i] / 13 == DIAMONDS) setColor(LIGHT_RED, BLACK);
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