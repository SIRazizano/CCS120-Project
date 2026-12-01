#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// =================================| Global Variables |==================================

// ------------------------------| Constants |--------------------------------
const int ROWS        = 8, 
          COLUMNS     = 8, 
          MAX_STEPS   = 20;

const string USERNAME = "demo", 
             PASSWORD = "ccs120";


// ---------------------------| Boolean Variables |----------------------------
bool startSet       = false;
bool destinationSet = false;


// --------------------------------| Integers |--------------------------------
int currentRow     = 0, currentColumn     = 0,
    destinationRow = 0, destinationColumn = 0;

int steps        = 0, 
    rejected     = 0,
    historyCount = 0;


// ----------------------| Character & Double Variables |----------------------
char   movement;
double accuracy;

// ---------------------------------| Arrays |---------------------------------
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

int directionRowHistory    [MAX_STEPS] = {};
int directionColumnHistory [MAX_STEPS] = {};
string directionHistory    [MAX_STEPS] = {};



// ====================================| Prototypes |=====================================

// ---------------------------| Display Functions |---------------------------
string  displayRoute                ();
void    displayMap                  ();
void    displayRules                ();
void    resetStatus                 ();
void    displayMenu                 ();
void    displayWelcome              ();
void    displayProgress             ();
void    displayInstructions         ();
void    addToHistory                ();
void    displaySummary              ();

// ------------------------------| Validations |------------------------------
bool    validateLogin               (string usernameInput, string passwordInput);
bool    validateStart               (char map[][COLUMNS]);
bool    validateDestination         (char map[][COLUMNS]);
bool    isAvailableNextStep         (int row, int column);
bool    isActiveRoute               ();
bool    isReached                   ();
bool    isSurrounded                ();
bool    isOutOfStartingBounds       ();
bool    isOutOfDestinationBounds    ();

// -------------------------------| Movements |-------------------------------
void    moveNorth                   (int &currentRow,    char map[][COLUMNS]);
void    moveSouth                   (int &currentRow,    char map[][COLUMNS]);
void    moveEast                    (int &currentColumn, char map[][COLUMNS]);
void    moveWest                    (int &currentColumn, char map[][COLUMNS]);
void    undoStep                    ();

int main() {

    // ---------------| Variables |---------------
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

    cout << endl;
    cout << "Login successful! Welcome " << USERNAME    << endl
                                                        << endl;

    displayRules();
    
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
                    else if(isOutOfStartingBounds()) {
                        cout << "Invalid cell. Try again." << endl;
                        continue;
                    }

                } while(validateStart(map));
                // * End of starting positions input *

                startSet = true;    // To avoid re-entering the starting position in the same run

                map[currentRow - 1][currentColumn - 1] = 'C';   // Display the current position in map, which is the starting position in this case, as C
                addToHistory();

                // * Prompt destination point. Repeat for invalid entries *
                do {

                    // * Ask for destination point, input in the same line. Row first, column second;
                    cout << "Enter destination position (row column): ";
                    cin >> destinationRow >> destinationColumn;

                    // * Avoiding destinations in blocked cells *
                    if(map[destinationRow - 1][destinationColumn - 1] == '#') 
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                    
                    // * Avoiding out-of-bounds destinations *
                    else if(isOutOfDestinationBounds()) 
                        cout << "Invalid cell. Try again." << endl;
                        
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
                    cout << endl
                         << endl;
                    break;
                }

                // * Check if the user exitted the movement (ended the task) *
                if(!isActiveRoute() && startSet && destinationSet) {
                    cout << "|!| Task is already ended |!|" 
                         << endl;
                    cout << "To restart the game, enter command 5. ." << endl
                                                                      << endl;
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

                    cout << endl;
                    
                    // * Respond according to input *
                    switch(movement) {

                        // * For north entries *
                        case 'n':
                        case 'N': {
                            moveNorth(currentRow, map);
                            if(isSurrounded()) {
                                cout << endl;
                                cout << "|!| Surrounded by blocked bounds |!|" << endl
                                     << "Task is automatically ended"          << endl;
                                
                                cout << endl;
                                movement = 'q';
                                continue;
                            }
                            break;
                        }
                        
                        // * For south entries *
                        case 's':
                        case 'S': {
                            moveSouth(currentRow, map);
                            if(isSurrounded()) {
                                cout << "|!| Surrounded by blocked bounds |!|" << endl
                                     << "Task is automatically ended"          << endl
                                                                               << endl;
                                movement = 'q';
                                continue;
                            }
                            break;
                        }

                        // * For east entries *
                        case 'e':
                        case 'E': {
                            moveEast(currentColumn, map);
                            if(isSurrounded()) {
                                cout << "|!| Surrounded by blocked bounds |!|" << endl
                                     << "Task is automatically ended"          << endl
                                                                               << endl;
                                movement = 'q';
                                continue;
                            }
                            break;
                        }

                        // * For west entries *
                        case 'w':
                        case 'W': {
                            moveWest(currentColumn, map);
                            if(isSurrounded()) {
                                cout << "|!| Surrounded by blocked bounds |!|" << endl
                                     << "Task is automatically ended"          << endl
                                                                               << endl;
                                movement = 'q';
                                continue;
                            }
                            break;
                        }

                        // * To undo a step *
                        case 'u':
                        case 'U': {
                            undoStep();
                            break;
                        }

                        // * To quit the movement progress (end the task) *
                        case 'q':
                        case 'Q': break;
                        default: {
                            cout << endl << "  |!| Invalid entry! |!|  " << endl;
                        }
                    }
                    
                    // * Calculate accuracy after each move *
                    accuracy = ((steps + rejected) ? static_cast<double>(steps) / (steps + rejected) * 100 : 0);

                    cout << endl;
                } while(isActiveRoute());
                // * End of movement movement process *
                
                // * Prompt a message according to the condition in which the movement process has ended *
                if((currentRow - 1 == destinationRow - 1) && (currentColumn - 1 == destinationColumn - 1))
                    cout << "=============|  DESTINATION REACHED!  |============="  << endl;

                else if(steps == MAX_STEPS)
                    cout << "=============|  STEPS LIMIT REACHED  |============="   << endl;

                else if(movement == 'q' || movement == 'Q')
                    cout << "=============|  Exited task  |============="           << endl
                         << "Reset the map to start a new simulation."              << endl;
                
                cout << endl;
                break;
            }

            // * Display progress *
            case 4: {
                displaySummary();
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

    // * Reset all changing variables *
    currentRow     =     0,   currentColumn  =     0,
    steps          =     0,   rejected       =     0,
    accuracy       =     0,   historyCount   =     0,
    movement       =   ' ',
    startSet       = false,   destinationSet   = false;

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

// * Display the Welcome label after successfully logging in *
void displayWelcome() {
    cout << "========================= " << "CAMPUS COURIER SIMULATOR " << " =========================" << endl
         << "Simulates a courier moving one cell at a time on an 8 x 8 campus map"                      << endl
         ;   
}



// * Display simulator rules & guidelines
void displayRules() {
    cout << "----------------------------| Rules & Guidelines |---------------------------------- "    << endl
         << "   1.  Rows and columns of the map are numbered 1 through 8."                             << endl
                                                                                                       << endl
         << "   2.  Before starting the movement process, add a starting position"                     << endl
         << "       and a destination (They are set once per run)."                                    << endl
                                                                                                       << endl
         << "   3.  Starting position and destination cannot be defined in the same"                   << endl
         << "       bulding."                                                                          << endl
                                                                                                       << endl
         << "   4.  Starting position, destination point, and movements are all"                       << endl
         << "       not allowed outside bounds (less than 1 or greater than 8)."                       << endl
         << "       or on blocked buldings (indicated as (#) in the map)."                             << endl
                                                                                                       << endl
         << "   5.  Cell movements: (N/n) for north (up), (S/s) for south (down),"                     << endl
         << "       (E/e) for east (right), and (W/w) for west (left)."                                << endl
                                                                                                       << endl
         << "   6.  Maximum successful steps is 20, attempting more before reaching"                   << endl
         << "       the selected destination will automatically end the simulation."                   << endl
                                                                                                       << endl
         << "   7.  Successful steps are added the history list respectively."                         << endl
                                                                                                       << endl
         << "   8.  During the movement process, each attempt is followed by the"                      << endl
         << "       corresponding progress details:"                                                   << endl
         << "       Current Position, Destination, Successful Steps, Rejected Steps,"                  << endl
         << "       History, and Accuracy."                                                            << endl
                                                                                                       << endl
         << "   9.  Accuracy is calculated as following:"                                              << endl
                                                                                                       << endl
         << "   \t\t\"Accuracy = Successful Steps ÷ Total Steps X 100\""                               << endl
                                                                                                       << endl
         << "   10. Undoing a step will remove the undone position from history,"                      << endl
         << "       yet it does not decrement the steps counter."                                      << endl
                                                                                                       << endl
                                                                                                       << endl
         << "   |!| Be careful from traps (being surrounded by bounds or blocked buldings) |!|"        << endl
         << "------------------------------------------------------------------------------------ "    << endl
                                                                                                       << endl
         ;
}



void displayMenu() {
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
    cout << endl;
}



void displayProgress() {

    // * For any floating-point values, display them with only two, rounded decimal places *
    cout << fixed << setprecision(2);

    // * Display first row of details: current position & destination *
    // |!| Line indentations under setw() are just to show that only the indented line is affected by setw() |!|
    cout << left << setw(21)
                    << "Current Position"
                 << ": ("
                 << currentRow - 1      
                 << ", "
                 << currentColumn - 1  
                 << ")"
         << right << setw(29)
                    << "Destination: ("
                  << destinationRow - 1
                  << ", "
                  << destinationColumn - 1
                  << ")"
         << endl;

    // * Display the second row of details: successful moves count & rejected moves count *
    cout << left  << setw(21)
                    << "Successful moves"
                  << ": "
                  << steps
                  << setw(20)
                    << ""
                  << "Rejected: " 
                  << rejected
                  << endl;

    // * Display the third row: how many successful moves and how many is remaining & accuracy *
    cout << left  << setw(21)  
                    << "History used"
                  << ": "
                  << steps
                  << " / "   << MAX_STEPS
                  << setw(15) 
                    << "" 
                  << "Accuracy: "
                  << accuracy
                  << "%"
        << endl;
}


// * Iterate through each element of directionHistory and return all of them combined in organized string then return that string *
string displayRoute() {
    string fullRoute;
    for(int point = 0; point < historyCount; point++) {

        if(point == historyCount) {
            fullRoute += directionHistory[point];
            break;
        }
        if(point % 5 == 0 && point != 0) {
            fullRoute += "\n";
            fullRoute += directionHistory[point];
            fullRoute += " -->";
        }
        else {
            fullRoute += directionHistory[point];
            if(point % 5 != 4 && point != 4)
                fullRoute += " -->";
        }        
        if(point != MAX_STEPS - 1) fullRoute += " ";
    }

    return fullRoute;
}


// * Display Route History *
void displaySummary() {

    // * The 1st Three Lines *
    cout << left
            << "Route History: "    << endl
            << displayRoute()       << endl
            << setw(20)
                << "Last Position"
            << ": " << directionHistory[historyCount - 1]
         << right
            << setw(22)
                << "Destintion"
            << ": " << "(" << destinationRow << "," << destinationColumn << ")"
            << endl;
    
    // * The 4th Line
    cout << left
            << setw(20)
                << "Successful Moves"
            << ": " << steps
         << right
            << setw(22)
                << "   Rejected"
            << ": " << rejected
            << endl;
    
    // * Th 5th line
    cout << left
            << setw(20)
                << "History Used"
            << ": " << steps << " / " << MAX_STEPS
            << setw(9)
                << ""
            << "Accuracy"
            << ": " << accuracy << "%"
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
        << endl
        << left
            << "Undo previous move: "<< "U/u"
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



// * Check bounds innitialization for both start and destination positions *
bool isOutOfStartingBounds() {
    return currentRow - 1 < 0 
           || 
           currentColumn - 1 < 0
           ||
           currentRow - 1 >= ROWS
           ||
           currentColumn - 1 >= COLUMNS
           ;
}



// * Check bounds innitialization for both start and destination positions *
bool isOutOfDestinationBounds() {
    return destinationRow - 1 < 0 
           || 
           destinationColumn - 1 < 0
           ||
           destinationRow - 1 >= ROWS
           ||
           destinationColumn - 1 >= COLUMNS
           ;
}



// * Check whether the courier is surrounded by (*)s and (#)s
bool isSurrounded() {
    return  !isAvailableNextStep(currentRow - 1, currentColumn)       // For south
            && 
            !isAvailableNextStep(currentRow + 1, currentColumn)       // For north
            && 
            !isAvailableNextStep(currentRow, currentColumn - 1)       // For west
            && 
            !isAvailableNextStep(currentRow, currentColumn + 1)       // For east
            ;
}


bool isAvailableNextStep(int row, int column) {
    return  !(row - 1 < 0    || (row - 1) + 1 > ROWS)                // Not out of vertical   bounds
            &&
            !(column - 1 < 0 || (column - 1) + 1 > COLUMNS)          // Not out of horizontal bounds
            &&
            !(map[row - 1][column - 1] == '*')                       // not previous point
            &&
            !(map[row - 1][column - 1] == '#')                        // Not a blocked cell
            ;
}



// * Check for movement task end (whether reached destination, steps limit reached, or quitted the process) *
bool isActiveRoute() {
    return  !isReached() 
            && 
            !(steps == MAX_STEPS)
            && 
            !(movement == 'q') 
            && 
            !(movement == 'Q')
            ;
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
        cout << "|!| Cannot move courier out of vertical bounds. Try again. |!|" << endl;
        rejected++;
        return;
    }

    else if(map[(currentRow - 1) - 1][currentColumn - 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|";
        rejected++;
        return;
    }

    else if(map[(currentRow - 1) - 1][currentColumn - 1] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| ";
        rejected++;
        return;
    }
    
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentRow--;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    steps++;
}



void moveSouth (int &currentRow, char map[][COLUMNS]) {
    if(currentRow + 1 > ROWS) {
        cout << "|!| Cannot move courier out of vertival bounds. Try again. |!|" << endl;
        rejected++;
        return;
    } 
    
    else if(map[(currentRow - 1) + 1][currentColumn - 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl;
        rejected++;
        return;
    }

    else if(map[(currentRow - 1) + 1][currentColumn - 1] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| ";
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentRow++;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    steps++;
}



void moveEast (int &currentColumn, char map[][COLUMNS]) {
    if(currentColumn + 1 > COLUMNS) {
        cout << "|!| Cannot move courier out of horizontal bounds. Try again. |!|" << endl;
        rejected++;
        return;
    } 
    
    else if(map[currentRow - 1][(currentColumn - 1) + 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl;
        rejected++;
        return;
    }

    else if(map[currentRow - 1][(currentColumn - 1) + 1] == '*') {
        cout << " |!| Cannot return to a previous successful step |!| ";
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentColumn++;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    steps++;
}



void moveWest (int &currentColumn, char map[][COLUMNS]) {
    if((currentColumn - 1) - 1  < 0) {
        cout << "|!| Cannot move courier out of horizontal bounds. Try again. |!|" << endl;
        rejected++;
        return;
    } 
    
    else if(map[currentRow - 1][(currentColumn - 1) - 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl;
        rejected++;
        return;
    }

    else if(map[currentRow - 1][(currentColumn - 1) - 1] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| ";
        rejected++;
        return;
    }
    
    map[currentRow - 1][currentColumn - 1] = '*';
    currentColumn--;
    map[currentRow - 1][currentColumn - 1] = 'C';

    addToHistory();
    steps++;
}


// * Undo a step *
void undoStep() {
    map[currentRow - 1][currentColumn - 1] = '.';
    historyCount--;

    currentRow    = directionRowHistory   [historyCount - 1];
    currentColumn = directionColumnHistory[historyCount - 1];

    map[currentRow - 1][currentColumn - 1] = 'C';
    steps--;
}



void addToHistory() {
    string currentPosition;
    if(historyCount > MAX_STEPS) return;

    currentPosition += "(";
    currentPosition += to_string(currentRow);
    currentPosition += ",";
    currentPosition += to_string(currentColumn);
    currentPosition += ")";

    directionHistory[historyCount] = currentPosition;
    
    directionRowHistory   [historyCount]    = currentRow;
    directionColumnHistory[historyCount]    = currentColumn;
    historyCount++;
}