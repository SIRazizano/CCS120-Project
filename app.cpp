/*

|!| LETS TRY .length() OR size(array) WITH VALIDATING ARRAYS |!|

*/

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ======================| Global Variables |======================

// --------| Constants |--------
const int ROWS        = 8, 
          COLUMNS     = 8, 
          STEPS_LIMIT = 20, 
          MAX_HISTORY = STEPS_LIMIT + 1;

const string USERNAME = "demo", 
             PASSWORD = "ccs120";


// --------| Boolean Variables |--------
bool startSet       = false;
bool destinationSet = false;


// --------| Integers |--------
int currentRow     = 0, currentColumn     = 0,
    destinationRow = 0, destinationColumn = 0;

int history      = 0, 
    rejected     = 0,
    historyCount = 0;


// --------| Character & Double Variables |--------
char   movement;
double accuracy;

// --------| Arrays |--------
char map[ROWS][COLUMNS] = {
    {'.', '.', '#', '.', '.', '.', '.', '.'},
    {'.', '#', '#', '.', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '#', '.', '.', '.'},
    {'#', '.', '#', '.', '#', '.', '#', '#'},
    {'.', '.', '#', '.', '.', '.', '#', '.'},
    {'.', '#', '#', '#', '.', '#', '.', '.'},
    {'.', '.', '.', '#', '.', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.'}
};

int directionRowHistory    [MAX_HISTORY] = {};
int directionColumnHistory [MAX_HISTORY] = {};
string directionHistory    [MAX_HISTORY] = {};



// ============================| Prototypes |=============================

// -------------------| Display Functions |-------------------
void displayMap             ();
void resetStatus            ();
void displayMenu            ();
void displayProgress        ();
void displayInstructions    ();
void addToHistory           ();


// -------------------| Validations |-------------------
bool validateStart          (char map[][COLUMNS]);
bool validateDestination    (char map[][COLUMNS]);
bool validateLogin          (string usernameInput, string passwordInput);
bool validateMovement       ();
bool isReached              ();



// -------------------| Movements |-------------------
void moveNorth  (int &currentRow,    char map[][COLUMNS]);
void moveSouth  (int &currentRow,    char map[][COLUMNS]);
void moveEast   (int &currentColumn, char map[][COLUMNS]);
void moveWest   (int &currentColumn, char map[][COLUMNS]);



// -------------------| Calculations |-------------------

int main() {

    // ----------| Variables |----------

    string usernameInput, 
           passwordInput;

    int choice;

    // -----| Login + Simple Authentication |-----
    cout << "========== LOGIN ==========" << endl;

    // * Login Validation *
    do {
        // * Prompt username  *
        cout << "Enter username: ";
        cin >> usernameInput;

        // * Validate username *
        if(usernameInput != USERNAME) {
            cout << "Username unavailable. Try again!" << endl;
            continue;
        }

        // * Prompt Password *
        cout << "Enter password: ";
        cin >> passwordInput;

        // * Validate Password *
        if(passwordInput != PASSWORD) {
            cout << "Password incorrect. Try again!" << endl;
            continue;
        }
    } while(validateLogin(usernameInput, passwordInput));   // Repeat as long as username OR password are incorrect
    // * End of Login Validation *

    cout << "Login successful. Welcome " << USERNAME << "!" << endl;
    
    // * Map Courier Menu Process *
    do{
        displayMenu();

        // * Prompt choice *
        cout << "Enter choice (1-7): ";
        cin >> choice;
        cout << endl;

        // * Respond According To The Choice *
        switch(choice) {

            // * Set Starting Position & Destination *
            case 1: {

                // * Avoiding Repeated Entries In The Same Run *
                if(startSet && destinationSet) {
                    cout << "|^| Already set destination! |^|" << endl;
                    break;
                }

                displayMap();
                cout << endl;

                // * Ask for starting position. Repeat for invalid entries *
                do {

                    // * Prompt starting position, input in the same line separated with spaces. Row first, column second *
                    cout << "Enter starting position (row column): ";
                    cin  >> currentRow >> currentColumn;

                    // * Avoiding starting positions in blocked cells *
                    if(map[currentRow - 1][currentColumn - 1] == '#') {
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                        continue; 
                    }

                    // * Avoiding out-of-bounds starting positions *
                    else if(currentRow - 1 < 0 || currentColumn - 1 < 0) {
                        cout << "Invalid cell. Try again." << endl;
                        continue;
                    }

                } while(validateStart(map));
                // * End of starting positions input *

                
                startSet = true;    // To avoid re-entering the starting position in the same run

                map[currentRow - 1][currentColumn - 1] = 'C';   // Display the current position in map, 
                                                                // which is the starting position in this 
                                                                // case, as C
                                                            
                // * Prompt destination point. Repeat for invalid entries *
                do {

                    // * Ask for destination point, input in the same line. Row first, column second;
                    cout << "Enter destination position (row column): ";
                    cin >> destinationRow >> destinationColumn;

                    // * Avoiding destinations in blocked cells *
                    if(map[destinationRow - 1][destinationColumn - 1] == '#') 
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                    
                    // * Avoiding out-of-bounds destinations *
                    else if(destinationRow - 1 < 0 || destinationColumn - 1 < 0) 
                        cout << "Invalid cell. Try again." << endl;
                    else if(destinationRow - 1 > 8 || destinationColumn - 1 > 8)
                        cout << "Invalid Entry, row and column must be 1 to 10 inclusive.";
                        
                    // * Avoiding destination point to be identically the starting point *
                    else if(destinationRow == currentRow && destinationColumn == currentColumn)
                        cout << "Destination point must be different from starting position!" << endl;
                    
                    continue;   // After each invalid entry, repeat prompting
                } while(validateDestination(map));
                // * End of destination point input *

                cout << endl;

                destinationSet = true;      // To avoid re-entering the destination position in the same run
                map[destinationRow - 1][destinationColumn - 1] = 'D';   // Display the destination position in map as D

                displayMap();
                break;
            }

            // * Show the map *
            case 2: {
                displayMap();
                break;
            }

            // * Start movement process *
            case 3: {

                // * Check that the user established starting and destination positions before movement *
                if(!startSet || !destinationSet) {
                    cout << "Cannot start movement without starting and destination positions!";
                    cout << endl;
                    break;
                }

                // * Check if the user exitted the movement (ended the task) *
                if(validateMovement()) {
                    cout << "Task is already ended." 
                         << endl;
                    cout << "To restart the game, enter command (5).";
                    break;
                }

                // * Show the map and details after each movement. Continue asking to move until conditions reached *
                do {

                    // * Show map, progress label, and instructions to movement *
                    displayMap();
                    displayProgress();
                    displayInstructions();

                    // * Ask for movement or exit *
                    cout << "Enter command (N/S/E/W), (U) to undo a step, or (Q) to end process: ";
                    cin >> movement;
                    
                    // * Respond according to input *
                    switch(movement) {

                        // * For north entries *
                        case 'n':
                        case 'N': {
                            moveNorth(currentRow, map);
                            break;
                        }
                        
                        // * For south entries *
                        case 's':
                        case 'S': {
                            moveSouth(currentRow, map);
                            break;
                        }

                        // * For east entries *
                        case 'e':
                        case 'E': {
                            moveEast(currentColumn, map);
                            break;
                        }

                        // * For west entries *
                        case 'w':
                        case 'W': {
                            moveWest(currentColumn, map);
                            break;
                        }

                        // * To undo a step *
                        case 'u':
                        case 'U': {
                            map[currentRow - 1][currentColumn - 1] = '.';
                            map[directionRowHistory[historyCount]][directionColumnHistory[historyCount]] = 'C';
                            break;
                        }

                        // * To quit the movement progress (end the task) *
                        case 'q':
                        case 'Q': break;
                        default: {
                            
                        }
                    }
                    
                    // * Calculate accuracy after each move *
                    accuracy = ((history + rejected) ? static_cast<double>(history) / (history + rejected) * 100 : 0);

                    cout << endl;
                } while(!validateMovement());
                // * End of movement movement process *

                break;
            }

            // * Display progress *
            case 4: {

                break;
            }

            // * Reset whole task *
            case 5: {
                resetStatus();
                cout << "Game reset!" << endl;

                break;
            }

            // * Close the program *
            case 6: {
                // for(string position : directionHistory) {
                //     cout << position;
                // }
                return 0;
            };

            // * Display error message for any invalid entry *
            default: cout << "Invalid input!" << endl;
        }

    } while(choice != 6);
    // * End of program *
}



// ============================| Function Dfinitions |============================


// --------------------| Value-Changing Functions |--------------------
void resetStatus() {

    // * Reset all variables *
    currentRow     = 0,  currentColumn  = 0,
    history        = 0,  rejected       = 0,
    accuracy       = 0,  historyCount   = 0,
    startSet       = false,
    destinationSet = false;

    // * Make a constant reference map so that the global map array is resetted accordingly *
    static const char ORIGINAL_ARRAY[ROWS][COLUMNS] = {
        {'.', '.', '#', '.', '.', '.', '.', '.'},
        {'.', '#', '#', '.', '#', '#', '#', '.'},
        {'.', '.', '.', '.', '#', '.', '.', '.'},
        {'#', '.', '#', '.', '#', '.', '#', '#'},
        {'.', '.', '#', '.', '.', '.', '#', '.'},
        {'.', '#', '#', '#', '.', '#', '.', '.'},
        {'.', '.', '.', '#', '.', '#', '.', '#'},
        {'#', '.', '.', '.', '.', '.', '.', '.'}
    };
    
    // * Reset the global map according to the constant array ORIGINAL_ARRAY *
    for(int row = 0; row < ROWS; row++) {
        for(int column = 0; column < COLUMNS; column++) {
            map[row][column] = ORIGINAL_ARRAY[row][column];
        }
    }

}



// --------------------| Display Functions |--------------------
void displayMenu() {
    cout << endl;
    // -----------------------| Menu |------------------------
    cout << "=============== MAIN MENU ===============" << endl
         << " 1. Set start and destination"             << endl
         << " 2. Show map"                              << endl
         << " 3. Move courier (N/S/E/W)"                << endl
         << " 4. Route history and counts"              << endl
         << " 5. Restart route"                         << endl
         << " 6. Exit"                                  << endl
         << "=========================================" << endl
                                                        << endl;
}



void displayMap() {

    // * Display columns header, start counting from 1 *
    cout << "    1 2 3 4 5 6 7 8 "    << endl
         << "  +-----------------+"   << endl;

    // * Display row numbering line & the whole map between the columns header and the row numbering line *
    for(int row = 0; row < ROWS; row++) {

        // * Start counting from 1 *
        cout << row + 1 << " | ";

        // * Display the map between the borders *
        for(int column = 0; column < COLUMNS; column++) {
            cout << map[row][column];
            if(column != COLUMNS) cout << " ";
        }

        cout << endl;
    }
}



void displayProgress() {

    // * For any floating-point values, display them with only two, rounded decimal places *
    cout << fixed << setprecision(2);

    // * Display first row of details: current position & destination *
    // |!| Line indentations under setw() are just to show that only the indented line is affected by setw() |!|
    cout << left << setw(18)
                    << "Current Position: "
                 << "("
                 << currentRow
                 << ", "
                 << currentColumn
                 << ")"
         << right << setw(28)
                    << "Destination: ("
                  << destinationRow
                  << ", "
                  << destinationColumn
                  << ")"
         << endl;

    // * Display the second row of details: successful moves count & rejected moves count *
    cout << left  << setw(18)
                    << "Successful moves: "
                  << setw(8)
                    << history
         << right << setw(22)
                    << "Rejected: " 
                  << rejected
                  << endl;

    // * Display the third row: how many successful moves and how many is remaining & accuracy *
    cout << left  << setw(18)  
                    << "History used: "
                  << history
                  << " / "   << STEPS_LIMIT

         << right << setw(24)  
                    << "Accuracy: "
                  << accuracy
                  << "%"
        << endl;
}


// * Display instructions for movement process *
void displayInstructions() {
    cout << endl;

    // * Display the first row: north & south movement instructions *
    // |!| Line indentations under setw() are just to show that only the indented line is affected by setw() |!|
    cout << left  << setw(7)
                    << "North: "
                  << "N/n"
         << right << setw(10)
                    << "South: "
                  << "S/s"
         << endl;

    // * Display the second row: east, west, and undo instructions *
    cout << left  << setw(7)
                    << "East: "
                  << "E/e"
         << right << setw(9)
                    << "West: "
                  << "W/w"
                  << setw(22)
                    << "Undo previous move: "
                  << "U/u"
         << endl;
    
    cout << endl;
}



// --------------------| Validation Functions |--------------------

// * Check login details *
bool validateLogin(string usernameInput, string passwordInput) {
    return usernameInput != USERNAME || passwordInput != PASSWORD;
}



// * Check starting position inputs *
bool validateStart(char map[][COLUMNS]) {
    return (map[currentRow - 1][currentColumn - 1] == '#') 
           || currentRow < 0 
           || currentColumn < 0;
}



// * Check destination inputs *
bool validateDestination(char map[][COLUMNS]) {
    return  map[destinationRow - 1][destinationColumn - 1] == '#' 
            || 
            destinationRow < 0 
            || 
            destinationColumn - 1 < 0 
            || 
            (destinationRow - 1 == currentRow - 1 && destinationColumn - 1 == currentColumn - 1)
            ||
            destinationRow - 1 > ROWS
            ||
            destinationColumn - 1 > COLUMNS;
    }



// * Check whether step is valid or not *



// * Check for movement task end (whether reached destination, steps limit reached, or quitted the process) *
bool validateMovement() {
    return    isReached() 
           || (history == STEPS_LIMIT)
           || movement == 'q' 
           || movement == 'Q';
}



// * Check if the user reached the destination *
bool isReached() {
    return    (currentRow    - 1 == destinationRow    - 1) 
           && (currentColumn - 1 == destinationColumn - 1);
}



// --------------------| Movement Functions |--------------------

// * Move the courier (current position) north (up) *
void moveNorth(int &currentRow, char map[][COLUMNS]) {

    if((currentRow - 1) - 1 < 0) {
        cout << "Cannot move courier out of vertical bounds. Try again." << endl;
        rejected++;
        return;
    } else if(map[(currentRow - 1) - 1][currentColumn - 1] == '#') {
        cout << "Cell blocked. Try again.";
        rejected++;
        return;
    }

    cout << "\n\n\n current details: " << "(" << currentRow - 1 << ", " << currentColumn << ")" << endl;
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentRow--;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    history++;
}



void moveSouth (int &currentRow, char map[][COLUMNS]) {
    if(currentRow + 1 > ROWS) {
        cout << "Cannot move courier out of bounds. Try again." << endl;
        rejected++;
        return;
    } else if(map[(currentRow - 1) + 1][currentColumn - 1] == '#') {
        cout << "Cell blocked. Try again." << endl;
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentRow++;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    history++;
}



void moveEast (int &currentColumn, char map[][COLUMNS]) {
    if(currentColumn + 1 > COLUMNS) {
        cout << "Cannot move courier out of bounds. Try again." << endl;
        rejected++;
        return;
    } else if(map[currentRow - 1][(currentColumn - 1) + 1] == '#') {
        cout << "Cell blocked. Try again." << endl;
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentColumn++;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    history++;
}



void moveWest (int &currentColumn, char map[][COLUMNS]) {
    if((currentColumn - 1) - 1  < 0) {
        cout << "Cannot move courier out of bounds. Try again." << endl;
        rejected++;
        return;
    } else if(map[currentRow - 1][(currentColumn - 1) - 1] == '#') {
        cout << "Cell blocked. Try again." << endl;
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentColumn--;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    history++;
}



void addToHistory() {
    string currentPosition;
    currentPosition += "(";
    currentPosition += to_string(currentRow);
    currentPosition += ",";
    currentPosition += to_string(currentColumn);
    currentPosition += ") --> ";

    directionHistory[historyCount] = currentPosition;
    historyCount++;
    if(historyCount > MAX_HISTORY) historyCount = 0;

    directionRowHistory[historyCount] = currentRow;
    directionColumnHistory[historyCount] = currentColumn;
}



/*

     1  2  3  4  5  6  7  8
    +---------------------+
 1 | S  .  #  .  .  .  .  .
 2 | .  #  #  .  #  #  #  .
 3 | .  .  .  .  #  .  .  .
 4 | #  .  #  .  #  .  #  #
 5 | .  .  #  .  .  .  #  .
 6 | .  #  #  #  .  #  .  .
 7 | .  .  .  #  .  #  .  #
 8 | #  .  .  .  .  .  .  D


*/
