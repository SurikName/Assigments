// Import libraries
#include <stdio.h>
#include <tchar.h>
#include <string>
#include <conio.h>
#include <iostream>
#include <ctime>
#include <windows.h>

using namespace std; // allows us not to write std:: every time

// Function declarations
void DisplayGrid();
void DisplayInput();
void FillSquare(int row, int col);
void CheckInput();
void CheckStatus();
void Init();

// Constants and global variables
const int ROWS = 3;
const int COLS = 3;
char grid[ROWS][COLS];
int filledSquares = 0;
char input = ' ';
int currentPlayer = 1;
bool inPlay = true; 

string name1 = "";
string name2 = "";

int main()
{

    cout << "Welcome to Noughts and Crosses!" << endl;
    cout << "Press Enter to start the 1 v 1 game" << endl;
    cin.ignore();

    char isNamed = ' ';
    cout << "Do you want to add your names or just use player 1 and player 2? (Press Y if yes) ";
    
    cin >> isNamed;
    if (toupper(isNamed) == 'Y') {
        cout << "First player: ";
        cin >> name1;
        cout << "Second player: ";
        cin >> name2;
    }
    system("pause");


    
    Init(); //sets the values for the start of the game

    do {
        system("cls"); //clears all the console lines
        cout << "Welcome to Noughts and Crosses!" << endl;
        DisplayGrid();
        DisplayInput();
        CheckInput();
        CheckStatus();
    } while (toupper(input) != 'F');

    cout << "Thanks for playing!" << endl;
    return 0;
}

void DisplayGrid() {
    cout << endl;
    cout << grid[0][0] << "|" << grid[0][1] << "|" << grid[0][2] << endl;
    cout << "-+-+-" << endl;
    cout << grid[1][0] << "|" << grid[1][1] << "|" << grid[1][2] << endl;
    cout << "-+-+-" << endl;
    cout << grid[2][0] << "|" << grid[2][1] << "|" << grid[2][2] << endl;
    cout << endl;
}

void DisplayInput() {

    string currentPlayerName = ""; //just a variable where we safe the text that will be output
    if (currentPlayer == 1) { //if it's the turn of the first player
        if (name1 != "") { //if the first player gave its nickname then we display it and make it colourful
            currentPlayerName = " (" + name1 + ")";
            currentPlayerName = "\033[1;32m" + currentPlayerName + "\033[0m";
            cout << "Player" << currentPlayer << currentPlayerName << ", it's your go!" << endl;
        }
        else { //if the first player didn't give their nickname, then we just display Player1 and make it colourful instead of the nickname
            string colourfulText = "\033[1;32mPlayer1\033[0m";
            cout << colourfulText << ", it's your go!" << endl;
        }
    }
    else if (currentPlayer == 2) { //basically same happens to the second player 
        if (name2 != "") { //if the name is given
            currentPlayerName = " (" + name2 + ")";
            currentPlayerName = "\033[1;31m" + currentPlayerName + "\033[0m";
            cout << "Player" << currentPlayer << currentPlayerName << ", it's your go!" << endl;
        }
        else {//and if the name is not given
            string colourfulText = "\033[1;31mPlayer2\033[0m";
            cout << colourfulText << ", it's your go!" << endl;
        }
    }
    

    cout << "Enter the key as shown below to correspond with the grid:" << endl << endl;
    cout << "Q|W|E" << endl;
    cout << "-+-+-" << endl;
    cout << "A|S|D" << endl;
    cout << "-+-+-" << endl;
    cout << "Z|X|C" << endl;
    cout << endl;
}

void FillSquare(int row, int col) {
    if (grid[row][col] != ' ') {
        cout << "That square is filled, please try again." << endl;
        CheckInput(); 
    }
    else {
        grid[row][col] = (currentPlayer == 1) ? 'X' : 'O';
        filledSquares++;        
    }
}

void CheckInput() {
    cin >> input;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid character, try again!" << endl;
        CheckInput();
        return;
    }

    input = toupper(input);

    switch (input) {
    case 'Q': FillSquare(0, 0); break;
    case 'W': FillSquare(0, 1); break;
    case 'E': FillSquare(0, 2); break;
    case 'A': FillSquare(1, 0); break;
    case 'S': FillSquare(1, 1); break;
    case 'D': FillSquare(1, 2); break;
    case 'Z': FillSquare(2, 0); break;
    case 'X': FillSquare(2, 1); break;
    case 'C': FillSquare(2, 2); break;
    case 'F': inPlay = false; return; 
    default:
        cout << "Invalid character, try again!" << endl;
        CheckInput();
        return;
    }
}

void CheckStatus() {
    char xo = (currentPlayer == 1) ? 'X' : 'O';
    bool won = false;

    if (
        (grid[0][0] == xo && grid[0][1] == xo && grid[0][2] == xo) ||
        (grid[1][0] == xo && grid[1][1] == xo && grid[1][2] == xo) ||
        (grid[2][0] == xo && grid[2][1] == xo && grid[2][2] == xo) ||

        (grid[0][0] == xo && grid[1][0] == xo && grid[2][0] == xo) ||
        (grid[0][1] == xo && grid[1][1] == xo && grid[2][1] == xo) ||
        (grid[0][2] == xo && grid[1][2] == xo && grid[2][2] == xo) ||

        (grid[0][0] == xo && grid[1][1] == xo && grid[2][2] == xo) ||
        (grid[0][2] == xo && grid[1][1] == xo && grid[2][0] == xo)
        )
    {
        system("cls");
        DisplayGrid();

        if (currentPlayer == 1 && name1 != "") { //if the first player won and they wrote their nickname, then we use it in our winning message
            string currentPlayerName = " (" + name1 + ")";
            currentPlayerName = "\033[1;33m" + currentPlayerName + "\033[0m";
            cout << "Player " << currentPlayer << currentPlayerName << " wins!" << endl;
        }
        else if (currentPlayer == 2 && name2 != "") { //same as the second player used their nickname, then we use it too
            string currentPlayerName = " (" + name2 + ")";
            currentPlayerName = "\033[1;33m" + currentPlayerName + "\033[0m";
            cout << "Player " << currentPlayer << currentPlayerName << " wins!" << endl;
        }
        else if (name1 == "" || name2 == "") { //if the player didn't give their own name, then we simply use Player1 or Player2
            string colourfulText = (currentPlayer == 1) ? "\033[1;32mPlayer1\033[0m" : "\033[1;31mPlayer2\033[0m";
            cout << colourfulText << " \033[1;33mwins\033[0m" << endl;
        } 
        
        won = true;
        inPlay = false;
    }
    else if (filledSquares == ROWS * COLS) {
        system("cls");
        DisplayGrid();
        cout << "It's a draw!" << endl;
        inPlay = false;
    }

    if (!inPlay) {
        cout << "Play again? (Any key = Yes, F = Quit): ";
        cin >> input;
        input = toupper(input);
        if (input != 'F') {
            Init();
            inPlay = true;
        }
    }
    else {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
}

void Init() {
    currentPlayer = 1;
    filledSquares = 0;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            grid[row][col] = ' ';
        }
    }
}
