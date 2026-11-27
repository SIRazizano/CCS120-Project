#include <iostream>
#include <iomanip>

using namespace std;

// ======================| Global Variables |======================

// --------| Constants |--------
const int ROWS        = 8, 
          COLUMNS     = 8, 
          STEPS_LIMIT = 20, 
          MAX_HISTORY = STEPS_LIMIT + 1;

const string USERNAME = "demo", 
             PASSWORD = "ccs120";


int currentRow     = 0, currentColumn     = 0,
    destinationRow = 0, destinationColumn = 0;

int history  = 0, 
    rejected = 0;

double accuracy;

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

// ============================| Prototypes |=============================

// -------------------| Display Functions |-------------------
void displayMap             (char map[][COLUMNS]);
void resetStatus            (char map[][COLUMNS]);
void displayMenu            ();
void displayProgress        ();
void displayInstructions    ();


// -------------------| Validations |-------------------
bool validateStart          (char map[][COLUMNS]);
bool validateDestination    (char map[][COLUMNS]);
bool validateLogin          (string usernameInput, string passwordInput);
bool isReached              ();
bool directionAttempted     ();


// -------------------| Movements |-------------------
void moveNorth  (int &currentRow,    char map[][COLUMNS]);
void moveSouth  (int &currentRow,    char map[][COLUMNS]);
void moveEast   (int &currentColumn, char map[][COLUMNS]);
void moveWest   (int &currentColumn, char map[][COLUMNS]);



// -------------------| Calculations |-------------------
void calculateAccuracy();

int main() {

    // ----------| Variables & Arrays |----------

    string usernameInput, 
           passwordInput;

    int choice;
    char directionHistory[][MAX_HISTORY] = {};

    // -----| Login + Simple Authentication |-----
    cout << "========== LOGIN ==========" << endl;
    do {
        cout << "Enter username: ";
        cin >> usernameInput;
        if(usernameInput != USERNAME) {
            cout << "Username unavailable. Try again!" << endl;
            continue;
        }

        cout << "Enter password: ";
        cin >> passwordInput;
        if(passwordInput != PASSWORD) {
            cout << "Password incorrect. Try again!" << endl;
            continue;
        }
    } while(validateLogin(usernameInput, passwordInput));

    cout << "Login successful. Welcome " << USERNAME << "!" << endl;

                                                            
    do{
        displayMenu();

        // Prompt choice
        cout << "Enter choice (1-7): ";
        cin >> choice;
        cout << endl;

        switch(choice) {
            case 1: {
                if(directionAttempted()) {
                    cout << "|^| Already set destination! |^|" << endl;
                    break;
                }
                displayMap(map);

                do {
                    cout << endl
                         << "Enter starting position (row column): ";
                    cin  >> currentRow >> currentColumn;

                    if(map[currentRow - 1][currentColumn - 1] == '#') {
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                        continue; 
                    }
                    else if(currentRow < 0 || currentColumn < 0) {
                        cout << "Invalid cell. Try again." << endl;
                        continue;
                    }

                } while(validateStart(map));
                
                map[currentRow - 1][currentColumn - 1] = 'C';

                do {
                    cout << "Enter destination position (row column): ";
                    cin >> destinationRow >> destinationColumn;

                    if(map[destinationRow - 1][destinationColumn - 1] == '#') 
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                    else if(destinationRow - 1 < 0 || destinationColumn - 1 < 0) 
                        cout << "Invalid cell. Try again." << endl;
                    else if(destinationRow == currentRow && destinationColumn == currentColumn)
                        cout << "Destination point must be different from starting position!" << endl;
                    else if(destinationRow - 1 > 8 || destinationColumn - 1 > 8)
                        cout << "Invalid Entry, row and column must be 1 to 10 inclusive.";
                    continue;

                } while(validateDestination(map));
                cout << endl;

                map[destinationRow - 1][destinationColumn - 1] = 'D';

                displayMap(map);
                break;
            }
            case 2: {
                displayMap(map);
                break;
            }
            case 3: {
                do {
                    char movement;
                    string newPosition;

                    displayMap(map);
                    displayProgress();
                    displayInstructions();

                    cout << "Enter command (N/S/E/W), or (U) to undo a step: ";
                    cin >> movement;
                    
                    if(movement == 'U' || movement == 'u') {}

                    switch(movement) {
                        case 'n':
                        case 'N': {
                            moveNorth(currentRow, map);
                            break;
                        }
                        case 's':
                        case 'S': {
                            moveSouth(currentRow, map);
                            break;
                        }
                        case 'e':
                        case 'E': {
                            moveEast(currentColumn, map);
                            break;
                        }
                        case 'w':
                        case 'W': {
                            moveWest(currentColumn, map);
                            break;
                        }
                        default: {
                            
                        }
                    }
                    calculateAccuracy();
                } while(!isReached());

                break;
            }
            case 4: {

                break;
            }
            case 5: {

                break;
            }
            case 6: break;
            default: cout << "Invalid input!" << endl;
        }
        
    } while(choice != 6);
}


// =====================| Function Dfinitions |=====================

void resetStatus(char map[][COLUMNS]) {
    currentRow = 0, currentColumn = 0;
    history = 0, rejected = 0, accuracy = 0;
    
    // -----------------| Reset Map |-----------------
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



void displayMap(char map[][COLUMNS]) {
    cout << "    1 2 3 4 5 6 7 8 "    << endl
         << "  +-----------------+"   << endl;


    for(int row = 0; row < ROWS; row++) {
        cout << row + 1 << " | ";
        for(int column = 0; column < COLUMNS; column++) {
            cout << map[row][column];
            if(column != COLUMNS) cout << " ";
        }

        cout << endl;
    }
}



void displayProgress() {
    cout << fixed << setprecision(2);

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

    cout << left  << setw(18)
                    << "Successful moves: "
                  << setw(8)
                    << history
         << right << setw(22)
                    << "Rejected: " 
                  << rejected
                  << endl;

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

void displayInstructions() {
    cout << left  << setw(10)
                    << "North: "
                  << "n/N"
         << right << setw(10)
                    << "South: "
                  << "S/s"
         << endl;
    cout << left  << setw(10)
                    << "East: "
                  << "E/e"
         << right << setw(10)
                    << "West: "
                  << "W/w"
         << endl;
}


// --------------------| Validation Functions |--------------------

bool validateLogin(string usernameInput, string passwordInput) {
    return usernameInput != USERNAME || passwordInput != PASSWORD;
}



bool validateStart(char map[][COLUMNS]) {
    return (map[currentRow - 1][currentColumn - 1] == '#') 
           || currentRow < 0 
           || currentColumn < 0;
}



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



bool isValidStep() {
    return    (currentRow - 1) - 1 < 0 
           || map[(currentRow - 1) - 1][currentColumn - 1] == '#'
           
           || currentRow + 1 > ROWS
           || map[(currentRow - 1) + 1][currentColumn - 1] == '#'
           
           || currentColumn + 1 > COLUMNS
           || map[currentRow - 1][(currentColumn - 1) + 1] == '#'
           
           || (currentColumn - 1) - 1 < 0
           || map[currentRow - 1][(currentColumn - 1) - 1] == '#';

}



bool isReached() {
    return    (currentRow - 1 == destinationRow - 1) 
           && (currentColumn - 1 == destinationColumn - 1) 
           || (history == STEPS_LIMIT);
}



bool directionAttempted() {
    return (destinationRow && destinationColumn);
}

// --------------------| Movement Functions |--------------------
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

    history++;
}



void calculateAccuracy() {
    accuracy = ((history + rejected) ? static_cast<double>(history) / (history + rejected) * 100 : 0);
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