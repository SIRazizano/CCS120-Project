/* =====================================================================
 * Program    : Campus Courier Route Simulator
 * Topic ID   : P01
 * Course     : CCS120 | Computational Thinking & Programming | Fall 2026/2027
 *
 * Purpose    : A console-based, C++ program that simulates a courier moving across the campus map.
 *              On an 8x8 map consisting of open and blocked cells, the courier moves one cell per 
 *              command (N/S/E/W), rejecting any invalid moves (blocked cell, outside
 *              the map, or a visited cell).
 *              The main result of the program is the route built from the accepted moves, 
 *              rather than a list of delivery records.
 * 
 * Features   : [Login Authentication], 
 *              [Rules Screen], 
 *              [Menu-Driven Interface], 
 *              [Start & Destination Validation],
 *              [N/S/E/W Movement With Move Validation], 
 *              [Route History (Up To 20 Steps)],
 *              [Successful & Rejected Move Counters],
 *              [Arrival, Step-Limit, And Quit Detection],
 *              [Route Restart]
 *              Extensions: [Undo a Move, Accuracy Calculation]
 * 
 *
 * Team | ID  : Abdulaziz Al-Rashed   | 2241100062
 *              Mohammad Ayed         | 2241100512
 *              Abdullateef Al-Nasser | 2241100075
 *              Mohammad Al-Hammadi   | 2251100628
 *              Saoud Al-Saeed        | 2241100744
 * 
 * Instructor : Mr. Sulaiman Khaled
 * Date       : Dec 15, 2026
 *
 * Demo login : username = winterIsComing   password = ccs120
 * ===================================================================== */

#include <iostream>     // Input and output stream
#include <iomanip>      // Input and output manipulation
#include <string>       // Optional: For string built-in functions

using namespace std;    // To use cout and cin instead of std::cout and std::cin

// =================================| Global Variables |==================================

// ------------------------------| Constants |--------------------------------
const int ROWS        = 8,
          COLUMNS     = 8, 
          MAX_STEPS   = 20;

const string USERNAME = "winterIsComing", 
             PASSWORD = "ccs120";

// ---------------------------| Boolean Variables |----------------------------
bool routeSet           = false;
bool simulationFinished = false;

// --------------------------------| Integers |--------------------------------
int startRow       = 0, startColumn       = 0,
    currentRow     = 0, currentColumn     = 0,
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

int directionRowHistory    [MAX_STEPS + 1] = {};    // The 20 movement rows + starting row
int directionColumnHistory [MAX_STEPS + 1] = {};    // The 20 movement columns + starting column
string directionHistory    [MAX_STEPS + 1] = {};    // The 20 steps + the starting position



// ====================================| Prototypes |=====================================

// ---------------------------| Display Functions |------------------------------
void    displayProgress             (string route);
string  displayRoute                ();
void    displayMap                  ();
void    displayRules                ();
void    resetStatus                 ();
void    displayMenu                 ();
void    displayWelcome              ();
void    displayProgress             ();
void    displayInstructions         ();
void    addToHistory                ();

// ------------------------------| Validations |---------------------------------
bool    isValidLogin                (string usernameInput, string passwordInput);
bool    isValidStart                (char map[][COLUMNS]);
bool    isValidDestination          (char map[][COLUMNS]);
bool    isActiveRoute               ();
bool    isReached                   ();
bool    isOutOfStartingBounds       ();
bool    isOutOfDestinationBounds    ();

// -------------------------------| Movements |-------------------------------
void    moveNorth                   (int &currentRow,    char map[][COLUMNS]);
void    moveSouth                   (int &currentRow,    char map[][COLUMNS]);
void    moveEast                    (int &currentColumn, char map[][COLUMNS]);
void    moveWest                    (int &currentColumn, char map[][COLUMNS]);
void    undoStep                    ();
void    movementProcess             ();

int main() {

    // ---------------| main Local Variables |---------------
    string usernameInput, 
           passwordInput;
    string route;

    int choice;
    int loginAttempts = 0;

    displayWelcome();

    // * Login + Simple Authentication *
    cout << "========== LOGIN ==========" << endl;


    // * Validating login credentials *

    // Repeat as long as username OR password are incorrect, OR login attempts are zero (the user's first entries)
    while(!isValidLogin(usernameInput, passwordInput) || loginAttempts == 0) {

        // * Prompt username  *
        cout << "Enter username: ";
        cin >> usernameInput;

        // * Validate username *
        if(usernameInput != USERNAME) {
            cout << "Username unavailable. Try again!" << endl;
            continue;
        }

        // * Prompt password *
        cout << "Enter password: ";
        cin  >> passwordInput;

        // * Validate Password *
        if(passwordInput != PASSWORD) {
            cout << "Password incorrect. Try again!" << endl;
            continue;
        }

        loginAttempts++;
    } 
    // * End of Login Validation *

    cout << endl;
    cout << "Login successful! Welcome " << USERNAME    << endl
                                                        << endl;

    displayRules();
    
    // * Map Courier Menu Process *
    do {
        displayMenu();

        // * Prompt choice *
        cout << "Enter choice (1-6): ";
        cin >> choice;
        cout << endl;

        // * Respond according to the choice *
        switch(choice) {

            // * Set starting position & destination *
            case 1: {

                // * Avoiding repeated entries after the first starting and destination points initialization *
                if(routeSet) {
                    cout << "|^| Starting and Destination positions are already set |^|" << endl
                                                                                        << endl;
                    break;
                }

                // * Ask the user to enter rows and columns for starting position and destination point *
                else {
                    displayMap();
                    cout << endl;
    
                    // * Ask for starting position. Repeat for invalid entries *
                    do {
    
                        // * Prompt starting position, input in the same line separated with spaces. Row first, column second *
                        cout << "Enter starting position (row column): ";
                        cin  >> currentRow >> currentColumn;
                        
                        // * Avoiding out-of-bounds starting positions *
                        if(isOutOfStartingBounds()) {
                            cout << "|!| Invalid cell. Try again |!|" << endl;
                            continue;
                        }

                        // * Avoiding starting positions in blocked cells *
                        else if(map[currentRow][currentColumn] == '#') {
                            cout << "|!| Cell blocked. Choose a valid, dotted cell |!|" << endl;
                            continue; 
                        }
    
                        cout << endl;
                    } while(!isValidStart(map));
                    // * End of starting positions input *

                    // * Display the starting position as C. Then append the starting point as the first element of the path history *
                    map[currentRow][currentColumn] = 'C';
                    addToHistory();

                    // * setting starting row and column for reset purposes *
                    startRow    = currentRow;
                    startColumn = currentColumn;
                    
                    // * Display the map where the starting point is set, so the user defines the destination point accordingly *
                    displayMap();

                    // * Prompt destination point. Repeat for invalid entries *
                    do {
    
                        // * Ask for destination point, input in the same line. Row first, column second;
                        cout << "Enter destination position (row column): ";
                        cin >> destinationRow >> destinationColumn;
                                            
                        // * Avoiding destinations in blocked cells *
                        if(map[destinationRow][destinationColumn] == '#') 
                            cout << "|!| Cell blocked, choose a valid, dotted cell |!|" << endl << endl;
                        
                        // * Avoiding out-of-bounds destinations *
                        else if(isOutOfDestinationBounds()) 
                            cout << "|!| Invalid cell. Try again |!|" << endl << endl;
                            
                        // * Avoiding destination point to be identically the starting point *
                        else if(destinationRow == currentRow && destinationColumn == currentColumn)
                            cout << "|!| Destination point must be different from starting position  |!|" << endl << endl;
                        
                        continue;   // After each invalid entry, repeat prompting
                        
                    } while(!isValidDestination(map));
                    // * End of destination point input *

                    // * Display the destination position in the map as D *
                    map[destinationRow][destinationColumn] = 'D';

                }
                cout << endl;

                // * To avoid multiple attempts for initializing starting and destination positions *
                routeSet = true;
                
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
                if(!routeSet) {
                    cout << "|!| Cannot start movement without starting and destination positions |!|";
                    cout << endl
                         << endl;
                    break;
                }

                // * Check if the user exited the movement (ended the task) *
                if(!isActiveRoute() && simulationFinished) {
                    cout << "|!| Task is already ended |!|" 
                         << endl;
                    cout << "To restart simulation, enter command 5."   << endl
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
                    
                    // * Start movement process (move and validate next moves) *
                    movementProcess();
                } while(isActiveRoute());
                // * End of movement process *

                // * Display the map for the last attempt *
                displayMap();
                
                simulationFinished = true;
                route = displayRoute();

                // ------------| Prompt a message according to the condition in which the movement process has ended |------------
                
                // * If the user successfully reached the destination *
                if(isReached()) {
                    cout << "=============|  DESTINATION REACHED  |============="  << endl
                         << "Reset the map to start a new simulation."             << endl 
                         << endl;
                    displayProgress(route);
                }

                // * If the user exceeded the limit of steps *
                else if(steps == MAX_STEPS)
                    cout << "=============|  STEPS LIMIT REACHED  |============="   << endl
                         << "Reset the map to start a new simulation."              << endl;

                // * If the user chose to quit the simulation before reaching the destination or exceeding the limit *
                else if(movement == 'q' || movement == 'Q')
                    cout << "=============|  EXITED TASK  |============="           << endl
                         << "Reset the map to start a new simulation."              << endl;
                
                cout << endl;
                break;
            }

            // * Display progress *
            case 4: {
                displayProgress(route);
                break;
            }

            // * Reset whole task (progress details and path taken on the map) *
            case 5: {

                // * Do not allow reset if no changes occured, and display a message telling that *
                if(steps == 0 && !simulationFinished) {
                    cout << "|!| No change to reset |!|" << endl
                                                         << endl;
                    break;
                }

                resetStatus();
                cout << "|!| Progress reset |!|" << endl
                                             << endl;

                break;
            }

            // * Close the switch statement with an exit prompt *
            case 6: {
                cout << "Ending program..." << endl 
                                            << endl;
                break;
            };

            // * Display error message for any invalid entry *
            default: {
                cout << "|!| Invalid Input |!|" << endl << endl;

                // * Allow cin to be used without infinite loops and clear the buffer for the next input *
                cin.clear();
                cin.ignore(1000, '\n');
            }

        }
        
    } while(choice != 6);
    // * End of the menu process *

    cout << "#^# Successfully exited the program. #^#";
    return 0;
}



// =============================================| Function Definitions |=============================================

// --------------------| Value-Changing Functions |--------------------
void resetStatus() {
        
    // * Reset all changing variables *
    steps              =     0,     rejected     = 0,
    accuracy           =     0,     historyCount = 0,
    simulationFinished = false;

    // * Make a constant reference map so that the global map array is reseted accordingly *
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

    // * Return the courier to the starting position and make sure the destination point is labeled D *
    currentRow    = startRow;
    currentColumn = startColumn;

    addToHistory();

    map[currentRow][currentColumn]         = 'C';
    map[destinationRow][destinationColumn] = 'D';
    
    // * Reset all path history (rows, columns, and full pairs)
    for(int i = 0; i < MAX_STEPS + 1; i++) {
        if(i == 0) continue;
        directionColumnHistory [i] = 0;
        directionRowHistory    [i] = 0;
        directionHistory       [i] = "";
    }

}



// --------------------| Display Functions |--------------------

// * Display the Welcome label after successfully logging in *
void displayWelcome() {
    cout << "========================= " << "CAMPUS COURIER SIMULATOR " << " =========================" << endl
                                                                                                        << endl
         << "Simulating a courier moving one cell at a time on an 8 x 8 campus map"                     << endl
                                                                                                        << endl
         << "============================================================================="             << endl
                                                                                                        << endl
         ;   
}



// * Display simulator rules & guidelines
void displayRules() {
    cout << "----------------------------| Rules & Guidelines |---------------------------------- "    << endl
                                                                                                       << endl 
         << "   1.  Rows and columns of the map are numbered 0 through 7."                             << endl
                                                                                                       << endl
         << "   2.  Before starting the movement process, add a starting position"                     << endl
         << "       and a destination (They are set once per run)."                                    << endl
                                                                                                       << endl
         << "   3.  Starting position and destination cannot be defined in the same"                   << endl
         << "       building."                                                                         << endl
                                                                                                       << endl
         << "   4.  Starting position, destination point, and movements are all"                       << endl
         << "       not allowed outside bounds (less than 0 or greater than 7)."                       << endl
         << "       or on blocked buildings (indicated as (#) in the map)."                            << endl
                                                                                                       << endl
         << "   5.  Cell movements: (N/n) for north (up), (S/s) for south (down),"                     << endl
         << "       (E/e) for east (right), (W/w) for west (left). or (U/u) to undo a moevement."      << endl
                                                                                                       << endl
         << "   6.  Maximum successful steps is 20, attempting more before reaching"                   << endl
         << "       the selected destination will automatically end the simulation."                   << endl
                                                                                                       << endl
         << "   7.  Successful steps are added to the history list respectively."                      << endl
                                                                                                       << endl
         << "   8.  During the movement process, each attempt is followed by the"                      << endl
         << "       corresponding progress details:"                                                   << endl
         << "       Current Position, Destination, Successful Steps, Rejected Steps,"                  << endl
         << "       History, and Accuracy."                                                            << endl
                                                                                                       << endl
         << "   9.  Accuracy is calculated as follows:"                                                << endl
                                                                                                       << endl
         << "   \t\t\"Accuracy = Successful Steps ÷ Total Steps X 100\""                               << endl
                                                                                                       << endl
         << "   10. Undoing a step will remove the undone position from history,"                      << endl
         << "       yet it does not decrement the steps counter."                                      << endl
                                                                                                       << endl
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

    // * Display columns header, start counting from 0 *
    cout << "    0 1 2 3 4 5 6 7 "    << endl
         << "  +-----------------+"   << endl;

    // * Display row numbering line & the whole map between the columns header and the row numbering line *
    for(int row = 0; row < ROWS; row++) {

        // * Start counting from 0 *
        cout << row << " | ";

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

    // * Display the upper border *
    for(int i = 1; i <= 65; i++) {
        cout << "-";
    }

    cout << endl;

    // * For any floating-point values, display them with only two, rounded decimal places *
    cout << fixed << setprecision(2);

    // * Display first row of details: current position & destination *
    // |!| Line indentations under setw() are just to show that only the indented line is affected by setw() |!|
    cout << left << setw(21)
                    << "Current Position"
                 << ": ("
                 << currentRow      
                 << ", "
                 << currentColumn  
                 << ")"
         << right << setw(30)
                    << "Destination: ("
                  << destinationRow
                  << ", "
                  << destinationColumn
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

    // * Display the bottom border *
    for(int i = 1; i <= 65; i++) {
        cout << "-";
    }
    cout << endl;
}


// * Iterate through each element of directionHistory and return all of them combined in organized string then return that string *
string displayRoute() {
    string fullRoute;

    // * Iterate through all available elements of the directionHistory array *
    for(int point = 0; point < historyCount; point++) {

        // * Organize the history string as a string of 5 positions per line *
        if(point % 5 == 0 && point != 0) {
            fullRoute += "\n";
            fullRoute += directionHistory[point];
            if(point == historyCount - 1) break;
            fullRoute += " -->";
        }

        else {
            fullRoute += directionHistory[point];
            if(point == historyCount - 1) break;
            if(point % 5 != 4 && point != 4)
                fullRoute += " -->";
        }        
        if(point != MAX_STEPS - 1) fullRoute += " ";
    }

    return fullRoute;
}


// * Display Route History *
void displayProgress(string route) {

    // * Display the upper border *
    for(int i = 1; i <= 65; i++) {
        cout << "-";
    }
    cout << endl
         << endl;

    // * The 1st Three Lines *
    cout << left
            << "Route History: "    << endl
            << route                << endl
                                    << endl
            << setw(20)
                << "Last Position"
            << ": " << directionHistory[historyCount - 1]
         << right
            << setw(21)
                << "Destination"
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
    
    // * The 5th line
    cout << left
            << setw(20)
                << "History Used"
            << ": " << steps << " / " << MAX_STEPS
            << setw(9)
                << ""
            << "Accuracy"
            << ": " << accuracy << "%"
            << endl
            << endl;

    // * Display the bottom border *
    for(int i = 1; i <= 65; i++) {
        cout << "-";
    }
    cout << endl;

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
bool isValidLogin(string usernameInput, string passwordInput) {
    return usernameInput == USERNAME && passwordInput == PASSWORD;
}



// * Check starting position inputs *
bool isValidStart(char map[][COLUMNS]) {
    return  !isOutOfStartingBounds()
            &&
            (map[currentRow][currentColumn] != '#') 
            && 
            currentRow >= 0 
            && 
            currentColumn >= 0
            ;
}



// * Check destination inputs *
bool isValidDestination(char map[][COLUMNS]) {
    return  !isOutOfDestinationBounds()
            &&
            map[destinationRow][destinationColumn] != '#' 
            && 
            destinationRow >= 0 
            && 
            destinationColumn >= 0
            && 
            (destinationRow != currentRow || destinationColumn != currentColumn)
            &&
            destinationRow < ROWS
            &&
            destinationColumn < COLUMNS;
}



// * Check bounds initialization for both start and destination positions *
bool isOutOfStartingBounds() {
    return currentRow < 0 
           || 
           currentColumn < 0
           ||
           currentRow >= ROWS
           ||
           currentColumn >= COLUMNS
           ;
}



// * Check bounds initialization for both start and destination positions *
bool isOutOfDestinationBounds() {
    return destinationRow < 0 
           || 
           destinationColumn < 0
           ||
           destinationRow >= ROWS
           ||
           destinationColumn >= COLUMNS
           ;
}



// * Check for movement task end (whether reached destination, steps limit reached, or quit the process) *
bool isActiveRoute() {
    return  !isReached() 
            && 
            steps != MAX_STEPS
            && 
            movement != 'q' 
            && 
            movement != 'Q'
            ;
}



// * Check if the user reached the destination *
bool isReached() {
    return (currentRow    == destinationRow) 
           && 
           (currentColumn == destinationColumn)
           ;
}



// --------------------| Movement Functions |--------------------

// * Move the courier (current position) north (up) *
void moveNorth(int &currentRow, char map[][COLUMNS]) {

    // * Check if the next step is out of upper bounds *
    if(currentRow - 1 < 0) {
        cout << "|!| Cannot move courier out of vertical bounds. Try again. |!|" << endl << endl;
        rejected++;
        return;
    }
    
    // * Check if the next step is a blocked cell *
    else if(map[currentRow - 1][currentColumn] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl << endl;
        rejected++;
        return;
    }

    // * Check if the next step is a visited cell *
    else if(map[currentRow - 1][currentColumn] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| " << endl << endl;
        rejected++;
        return;
    }
    
    
    map[currentRow][currentColumn] = '*';
    currentRow--;
    map[currentRow][currentColumn] = 'C';

    addToHistory();
    steps++;
}



// * Move the courier (current position) south (down) *
void moveSouth (int &currentRow, char map[][COLUMNS]) {

    // * Check whether the next step is out of bottom bounds *
    if(currentRow + 1 >= ROWS) {
        cout << "|!| Cannot move courier out of vertical bounds. Try again. |!|" << endl << endl;
        rejected++;
        return;
    } 
    
    // * Check whether the next step is a blocked cell *
    else if(map[currentRow + 1][currentColumn] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl << endl;
        rejected++;
        return;
    }
    
    // * Check whether the next step is a visited cell *
    else if(map[currentRow + 1][currentColumn] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| " << endl << endl;
        rejected++;
        return;
    }
    
    map[currentRow][currentColumn] = '*';
    currentRow++;
    map[currentRow][currentColumn] = 'C';

    addToHistory();
    steps++;
}



// * Move the courier (current position) east (right) *
void moveEast (int &currentColumn, char map[][COLUMNS]) {

    // * Check whether the next step is out of righ bounds *
    if(currentColumn + 1 >= COLUMNS) {
        cout << "|!| Cannot move courier out of horizontal bounds. Try again. |!|" << endl << endl;
        rejected++;
        return;
    } 
    
    // * Check whether the next step is a blocked cell *
    else if(map[currentRow][currentColumn + 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl << endl;
        rejected++;
        return;
    }

    // * Check whether the next step is a visited cell *
    else if(map[currentRow][currentColumn + 1] == '*') {
        cout << " |!| Cannot return to a previous successful step |!| " << endl << endl;
        rejected++;
        return;
    }
    
    map[currentRow][currentColumn] = '*';
    currentColumn++;
    map[currentRow][currentColumn] = 'C';

    addToHistory();
    steps++;
}



// * Move the courier (current position) west (left) *
void moveWest (int &currentColumn, char map[][COLUMNS]) {

    // * Check whether the next step is out of the left bounds*
    if(currentColumn - 1  < 0) {
        cout << "|!| Cannot move courier out of horizontal bounds. Try again. |!|" << endl << endl;
        rejected++;
        return;
    } 
    
    // * Check whether the next step is a blocked cell *
    else if(map[currentRow][currentColumn - 1] == '#') {
        cout << "|!| Cell blocked. Try again. |!|" << endl << endl;
        rejected++;
        return;
    }

    // * Check whether the next step is a visited cell *
    else if(map[currentRow][currentColumn - 1] == '*') {
        cout << " |!| Cannot return to a previous successful step! |!| " << endl << endl;
        rejected++;
        return;
    }
    
    map[currentRow][currentColumn] = '*';
    currentColumn--;
    map[currentRow][currentColumn] = 'C';

    addToHistory();
    steps++;
}


// * Undo a step *
void undoStep() {

    // * Check whether there is only the starting position in the route history using historyCount *
    if(historyCount - 1 == 0) {
        cout << "No previous movement to undo." << endl;
        return;
    }
    map[currentRow][currentColumn] = '.';
    historyCount--;

    currentRow    = directionRowHistory   [historyCount - 1];
    currentColumn = directionColumnHistory[historyCount - 1];

    map[currentRow][currentColumn] = 'C';
    steps--;

    accuracy = ((steps + rejected) ? static_cast<double>(steps) / (steps + rejected) * 100 : 0);
}



// * The whole movement function (Main Menu's case 3) *
void movementProcess() {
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
            undoStep();
            break;
        }

        // * To quit the movement progress (end the task) *
        case 'q':
        case 'Q': break;
        
        // * For any invalid entries *
        default: {
            cout << endl << " |!| Invalid Entry |!| " << endl;

            // * Allow cin to be used without infinite loops and clear the buffer for the next input *
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    accuracy = ((steps + rejected) ? static_cast<double>(steps) / (steps + rejected) * 100 : 0);
}



// * Add the current position to directionHistory *
void addToHistory() {
    string currentPosition;
    if(historyCount > MAX_STEPS) return;

    currentPosition += "(";
    currentPosition += to_string(currentRow);
    currentPosition += ",";
    currentPosition += to_string(currentColumn);
    currentPosition += ")";

    directionHistory       [historyCount]    = currentPosition;
    directionRowHistory    [historyCount]    = currentRow;
    directionColumnHistory [historyCount]    = currentColumn;
    historyCount++;
}