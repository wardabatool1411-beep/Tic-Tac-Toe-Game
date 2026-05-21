#include <iostream>
#include <vector>
#include <string>
#include <sstream> // Isko add kiya gaya hai 'to_string' wale error ko fix karne ke liye

using namespace std;

// Boards are usually represented in arrays for speed and simple handling.
// Grid positions from 1 to 9 for easier user input mapping.
const int NUM_CELLS = 9;
const int NUM_PLAYERS = 2;

// These character symbols represent the pieces on the board.
const char PLAYER1_SYMBOL = 'X'; // Often Player 1
const char PLAYER2_SYMBOL = 'O'; // Often Player 2
const char EMPTY_CELL = ' ';

// Function to handle printing fancy colors in console based on OS support.
// Uses ANSI escape codes which are widely supported on many modern terminals.
string getColorCell(int cell_number, char cell_content) {
    if (cell_content == PLAYER1_SYMBOL) {
        return "\033[34mX\033[0m"; // Blue color for Player 1 (X)
    } else if (cell_content == PLAYER2_SYMBOL) {
        return "\033[31mO\033[0m"; // Red color for Player 2 (O)
    } else {
        // Purane compilers ke liye stringstream ka use (to_string ki jagah)
        stringstream ss;
        ss << cell_number;
        return "\033[37m" + ss.str() + "\033[0m";
    }
}

// Function to clear the screen (OS dependent)
void clearScreen() {
    #ifdef _WIN32
        system("cls"); // For Windows
    #else
        system("clear"); // For macOS and Linux
    #endif
}

// Function to print a separator line with borders for the design aspect
void printSeparator() {
    cout << "\t-+---+---+-" << endl;
}

// Function to display the game board visually
void displayBoard(const vector<char>& board) {
    clearScreen(); // Clears before drawing for "game screen" feel

    // Decorative title with design touches
    cout << endl << endl;
    cout << "\t=====================" << endl;
    cout << "\t TIC TAC TOE GAME UI" << endl;
    cout << "\t=====================" << endl << endl;
    
    // Player turn information and color legend
    cout << "\t[Legend: P1 (\033[34mX\033[0m) - Blue | P2 (\033[31mO\033[0m) - Red]" << endl << endl;

    cout << "\tCurrent Game State:" << endl;
    printSeparator(); // Starting line border

    for (int i = 0; i < NUM_CELLS; ++i) {
        // Starts each line with ' | ' to make the grid look better
        if (i % 3 == 0) cout << "\t ";

        // Output current cell content in specific colors
        cout << getColorCell(i + 1, board[i]);

        if ((i + 1) % 3 != 0) {
            // Separator between columns within a row
            cout << " | ";
        } else {
            // End of row
            cout << endl;
            // Draw a horizontal line after each full row except the last one
            printSeparator();
        }
    }
    cout << endl; // Extra line after the entire board
}

// Function to handle player turn: gets input, updates board
bool playerMove(vector<char>& board, char player_symbol) {
    int playerInput;
    bool isValidMove = false;
    
    string playerName = (player_symbol == PLAYER1_SYMBOL) ? "Player 1 (\033[34mX\033[0m)" : "Player 2 (\033[31mO\033[0m)";

    while (!isValidMove) {
        cout << "\tIt's " << playerName << "'s turn. Enter cell number (1-9): ";
        
        // Error handling for non-integer inputs to prevent issues
        if (!(cin >> playerInput)) {
            cout << "\tInvalid input type! Please enter a number." << endl;
            cin.clear(); // Clear error flags
            cin.ignore(1000, '\n'); // Ignore non-numeric input remaining in buffer
            continue; // Go to start of while loop
        }

        // Input range validation
        if (playerInput < 1 || playerInput > 9) {
            cout << "\tError: Input must be between 1 and 9! Try again." << endl;
            continue;
        }

        // Converting user input (1-based index) to array-based index (0-based)
        int index = playerInput - 1;

        // Check if the selected cell is available
        if (board[index] != EMPTY_CELL) {
            cout << "\tError: That cell is already occupied! Try another one." << endl;
        } else {
            // Mark chosen cell with current player symbol
            board[index] = player_symbol;
            isValidMove = true; // Signals a correct choice, breaks while loop
        }
    }
    return true; // Used to indicate a move happened
}

// Function to check if a single line (row/column/diagonal) has a win condition met.
bool checkLine(char c1, char c2, char c3, char& winner) {
    if (c1 != EMPTY_CELL && c1 == c2 && c2 == c3) {
        winner = c1;
        return true;
    }
    return false;
}

// Function to check all possible win combinations (8 total lines to check)
bool checkForWinner(const vector<char>& board, char& winner) {
    // 1. Check for winning Rows (rows index mapping: 0-2, 3-5, 6-8)
    if (checkLine(board[0], board[1], board[2], winner)) return true;
    if (checkLine(board[3], board[4], board[5], winner)) return true;
    if (checkLine(board[6], board[7], board[8], winner)) return true;

    // 2. Check for winning Columns (column index mapping: 0-3-6, 1-4-7, 2-5-8)
    if (checkLine(board[0], board[3], board[6], winner)) return true;
    if (checkLine(board[1], board[4], board[7], winner)) return true;
    if (checkLine(board[2], board[5], board[8], winner)) return true;

    // 3. Check for winning Diagonals (index mapping: 0-4-8, 2-4-6)
    if (checkLine(board[0], board[4], board[8], winner)) return true;
    if (checkLine(board[2], board[4], board[6], winner)) return true;

    // No winner yet
    return false;
}

// Function to check if all cells are filled (possible draw state)
bool checkDrawCondition(const vector<char>& board) {
    for (int i = 0; i < NUM_CELLS; ++i) {
        if (board[i] == EMPTY_CELL) {
            // A space is available, so it cannot be a draw yet.
            return false;
        }
    }
    // All cells are full without a winner previously declared, indicating a draw.
    return true;
}

// Function to handle switching between players after each turn
void switchPlayer(int& currentPlayerIndex) {
    currentPlayerIndex = (currentPlayerIndex + 1) % NUM_PLAYERS;
}

// Main game logic function
int main() {
    // Game initialization and state handling
    vector<char> gameBoard(NUM_CELLS, EMPTY_CELL); 
    char winnerSymbol = EMPTY_CELL; 
    int currentPlayerIndex = 0; 
    bool isGameOver = false; 

    char playerSymbols[NUM_PLAYERS] = { PLAYER1_SYMBOL, PLAYER2_SYMBOL }; 

    clearScreen();

    // Main Game Loop
    while (!isGameOver) {
        displayBoard(gameBoard); 
        
        char currentSymbol = playerSymbols[currentPlayerIndex];

        playerMove(gameBoard, currentSymbol); 
        displayBoard(gameBoard); 

        // Check if current move led to a win
        if (checkForWinner(gameBoard, winnerSymbol)) {
            isGameOver = true; 
            
            cout << endl << "\t";
            if (winnerSymbol == PLAYER1_SYMBOL) {
                cout << "\033[34m?? CONGRATULATIONS! PLAYER 1 (X) WINS THE GAME! ??\033[0m" << endl;
            } else if (winnerSymbol == PLAYER2_SYMBOL) {
                cout << "\033[31m?? CONGRATULATIONS! PLAYER 2 (O) WINS THE GAME! ??\033[0m" << endl;
            } else {
                cout << "Wait, something went wrong. Cannot identify winner." << endl;
            }
        
        // Check for draw only if no winner was found
        } else if (checkDrawCondition(gameBoard)) {
            isGameOver = true; 
            cout << endl << "\t\033[33m?? IT'S A DRAW! BATTLE OF THE MINDS ENDS IN EQUALITY. ??\033[0m" << endl;
        
        // If not end of game, switch to other player
        } else {
            switchPlayer(currentPlayerIndex); 
        }
    }
    
    // Prompt before closing
    cout << endl << "\tPress Enter to exit game...";
    cin.ignore();
    cin.get();

    return 0;
}
