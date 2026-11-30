#include<iostream>
#include <windows.h> // Provides Windows console color controls.
using namespace std;

const int PLAYERS = 2; // the game always has 2 players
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



int main(){
string names[PLAYERS];
int colors[PLAYERS];
bool isComputer[PLAYERS];
setupPlayers(names, colors, isComputer, false);
cout<<names[0]<<endl;
cout<<colors[0]<<endl;
cout<<isComputer[0]<<endl;

cout<<names[1]<<endl;
cout<<colors[1]<<endl;
cout<<isComputer[1]<<endl;


    return 0;
}
