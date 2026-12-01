#include<iostream>
#include<iomanip>
#include <windows.h> // Provides Windows console color controls.
#include<fstream>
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

const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;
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
//helper functions 1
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
//Common Fucntions
void setColor(int textColor, int bgColor) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); // Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); // Apply colors.
}

//// Read the names and colours of both players
//3rd setupPlayers
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer) {
    //{9, 11, 13, 14};
    int colorValues[4] = {BLUE, CYAN, MAGENTA, YELLOW};
    string colorNames[4] = {"Blue", "Cyan", "Magenta", "Yellow"};
    for(int i = 0; i<PLAYERS; i++){
    if(vsComputer == 1 && i == 1){
        names[1] = "Computer";
        isComputer[1] = true;
        if(colors[0] != 9){
            colors[1] = 9;
        }
        else{
            colors[1] = 11;
        }
    continue;     
    }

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
      if(colors[0] == 9){
        setColor(GREY, BLACK);
        cout<<"1. Blue (taken)   ";         
      }
      else{
         setColor(BLUE, BLACK);
        cout<<"1. Blue   ";
      }
      if(colors[0] == 11){
        setColor(GREY, BLACK);
        cout<<"2. Cyan (taken)   ";         
      }
      else{
         setColor(CYAN, BLACK);
        cout<<"2. Cyan   ";
      }
      if(colors[0] == 13){
        setColor(GREY, BLACK);
        cout<<"3. Magenta (taken)   ";         
      }
      else{
         setColor(MAGENTA, BLACK);
        cout<<"3. Magenta   ";
      }
      if(colors[0] == 13){
        setColor(GREY, BLACK);
        cout<<"4. Yellow (taken)   ";         
      }
      else{
         setColor(YELLOW, BLACK);
        cout<<"4. Yellow   ";
      }
    setColor(WHITE, BLACK);  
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
// Each card is an integer from 0 to 51: suit * 13 + value.
int getSuit(int card) {
    return card / 13;
}

// Values run from 0 (Ace) to 12 (King); 9 represents a 10.
int getValue(int card) {
    return card % 13;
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
        cout << char(6);
    else if (suit == HEARTS)
        cout << char(3);
    else if (suit == DIAMONDS)
        cout << char(4);
    else
        cout << char(5); // The remaining suit is Clubs.

    // If the symbols do not display, use S, H, D, and C instead.
}
void printPadding(int card) {
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}

int main(){

int deckSize = 28;
int topCard = 9;
        cout<<"Draw pile: "<<deckSize<<" cards"<<setw(8)<<" "<<"Top card:"<<endl;
    cout<<setw(32)<<" "<<"+-----+"<<endl;
    cout<<setw(32)<<" "<<"|";
    printValue(topCard);
    printSuit(topCard);
    printPadding(topCard);
    cout<<endl;


    return 0;
}
