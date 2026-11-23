#include <iostream>
#include <iomanip>

using namespace std;

// ----| Global Variables |----
const int ROWS = 8, COLUMNS = 8, STEPS_LIMIT = 20;

// ===================| Prototypes |====================
void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]);
void displayMenu();
void resetStatus(int currentRow, int currentColumn, char map[][COLUMNS]);

int currentRowPosition(int map[][COLUMNS]);
int currentColumnPosition(int map[][COLUMNS]);

// -------------------| Validations |-------------------
bool validateStart          (int currentRow, int currentColumn, char map[][COLUMNS]);
bool validateDestination    (int destinationRow, int destinationColumn, int currentRow, int currentColumn, char map[][COLUMNS]);
bool validateFinishedRoute  (int currentRow, int currentColumn, int destinationRow, int destinationColumn, int countSteps);


// -------------------| Movements |-------------------
void moveNorth (int &currentRow, int &currentColumn, char map[][COLUMNS]);
void moveSouth (int &currentRow, int &currentColumn, char map[][COLUMNS]);
void moveEast  (int &currentRow, int &currentColumn, char map[][COLUMNS]);
void moveWest  (int &currentRow, int &currentColumn, char map[][COLUMNS]);

int main() {
    // -----| Constants |-----
    const int DIRECTION_COLUMNS = 2;

    // -----| Variables & Arrays |-----
    string username = "demo", password = "ccs120";
    string usernameInput, passwordInput;
    int choice, currentRow, currentColumn, destinationRow, destinationColumn;
    int countSteps = 0, rejectedSteps = 0;
    double average = 0;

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

    char userDirections[][DIRECTION_COLUMNS] = {};

    // -----| Login + Simple Authentication |-----
    cout << "========== LOGIN ==========" << endl;
    do {
        cout << "Enter username: ";
        cin >> usernameInput;
        if(usernameInput != username) {
            cout << "Username unavailable. Try again!" << endl;
            continue;
        }

        cout << "Enter password: ";
        cin >> passwordInput;
        if(passwordInput != password) {
            cout << "Password incorrect. Try again!" << endl;
            continue;
        }
    } while(usernameInput != username || passwordInput != password);
    cout << "Login successful. Welcome " << username << "!" << endl;

                                                            
    do{
        // ---| Display The First Menu |---
        displayMenu();

        // Prompt choice
        cout << "Enter choice (1-7): ";
        cin >> choice;
        switch(choice) {
            case 1: {
                resetStatus(currentRow, currentColumn, map);
                generateMap(ROWS, COLUMNS, map);

                do {
                    cout << endl
                         << "Enter starting position (row column): ";
                    cin >> currentRow >> currentColumn;

                    if(map[currentRow - 1][currentColumn - 1] == '#') {
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                        continue; 
                    }
                    else if(currentRow < 0 || currentColumn < 0) {
                        cout << "Invalid cell. Try again." << endl;
                        continue;
                    }

                } while(validateStart(currentRow, currentColumn, map));
                
                map[currentRow - 1][currentColumn - 1] = 'C';

                generateMap(ROWS, COLUMNS, map);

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

                } while(validateDestination(destinationRow, destinationColumn, currentRow, currentColumn, map));

                map[destinationRow - 1][destinationColumn - 1] = 'D';
                break;
            }
            case 2: {
                generateMap(ROWS, COLUMNS, map);
                break;
            }
            case 3: {
                do {
                    char movement;
                    string newPosition;
                    
                    generateMap(ROWS, COLUMNS, map);

                    cout << left << setw(18)
                                 << "Current Position"
                                 << ": " << "("
                                         << currentRow
                                         << ", "
                                         << currentColumn
                                         << ")"
                         << right << setw(28)
                                  << "Destination"
                                  << ": " << "("
                                          << destinationRow
                                          << ", "
                                          << destinationColumn
                                          << ")"
                                  << endl;

                    cout << left << setw(18)
                                 << "Successful moves"
                                 << ": " << countSteps
                                 << right << setw(28)
                                 << "Rejected"
                                 << ": " << rejectedSteps
                                 << endl;
                    
                    cout << left << setw(18)
                                 << "History used"
                                 << ": " << countSteps
                                         << " / "
                                         << STEPS_LIMIT
                        << right << setw(28)
                                 << "Accuracy"
                                 << ": " << average
                                         << " %"
                                 << endl;
                                 
                    cout << "Enter command (N/S/E/W): ";
                    cin >> movement;

                    switch(movement) {
                        case 'n':
                        case 'N': {
                            moveNorth(currentRow, currentColumn, map);
                            
                            countSteps++;
                            break;
                        }
                        case 's':
                        case 'S': {
                            moveSouth(currentRow, currentColumn, map);
                            break;
                        }
                        case 'e':
                        case 'E': {
                            moveEast(currentRow, currentColumn, map);
                            break;
                        }
                        case 'w':
                        case 'W': {
                            moveWest(currentRow, currentColumn, map);
                            break;
                        }
                        default: {
    
                        }
                    }
                } while(validateFinishedRoute(currentRow, currentColumn, destinationRow, destinationColumn, countSteps));
                break;
            }
            case 4: {

                break;
            }
            case 5: {

                break;
            }
            case 6: {

                break;
            }
            case 7: {

                break;
            }
            default: {

            }
        }
        
        // -----| Map Generation |-----
        generateMap(ROWS, COLUMNS, map);
    } while(choice != 7);
}


// =====================| Function Dfinitions |=====================

void resetStatus(int currentRow, int currentColumn, char map[][COLUMNS]) {
    currentRow = 0, currentColumn = 0;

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

void displayMenu() {
    cout << endl;
    // -----------------------| Menu |------------------------
    cout << "=============== MAIN MENU ===============" << endl
         << " 1. Set start and destination"             << endl
         << " 2. Show map"                              << endl
         << " 3. Move courier (N/S/E/W)"                << endl
         << " 4. Route history and counts"              << endl
         << " 5. Undo last move"                        << endl
         << " 6. Restart route"                         << endl
         << " 7. Exit"                                  << endl
         << "=========================================" << endl
                                                        << endl;
}

void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]) {
    // --------| Map Column Header |--------
    cout << "    1 2 3 4 5 6 7 8 "    << endl
         << "  +-----------------+"   << endl;


    for(int row = 0; row < rowLimit; row++) {
        cout << row + 1 << " | ";
        for(int column = 0; column < columnLimit; column++) {
            cout << map[row][column];
            if(column != columnLimit) cout << " ";
        }

        cout << endl;
    }
}

// -----------------------------| Validation Functions |-----------------------------
bool validateStart(int currentRow, int currentColumn, char map[][COLUMNS]) {
    return (map[currentRow - 1][currentColumn - 1] == '#') 
           || currentRow < 0 
           || currentColumn < 0;
}

bool validateDestination(int destinationRow, int destinationColumn, int currentRow, int currentColumn, char map[][COLUMNS]) {
    return  (map[destinationRow - 1][destinationColumn - 1] == '#' && destinationRow < 0) 
            || 
            destinationColumn - 1 < 0 
            || 
            (destinationRow - 1 == currentRow - 1 && destinationColumn - 1 == currentColumn - 1)
            ||
            destinationRow - 1 > 8
            ||
            destinationColumn - 1 > 8;
    }

bool validateFinishedRoute(int currentRow, int currentColumn, int destinationRow, int destinationColumn, int countSteps) {
    return    (currentRow - 1 != destinationRow - 1) 
           && (currentColumn - 1 != destinationColumn - 1) 
           || (countSteps < STEPS_LIMIT);
}

// -----------------------------| Movement Functions |-----------------------------
void moveNorth(int &currentRow, int &currentColumn, char map[][COLUMNS]) {
    if(currentRow - 1 < 0) {
        cout << "Cannot move courier out of vertical bounds. Try again." << endl;
        return;
    } else if(map[currentRow - 1][currentColumn - 1] == '#') {
        cout << "Cell blocked. Try again.";
        return;
    }

    cout << "\n\n\n current details: " << "(" << currentRow << ", " << currentColumn << ")" << endl;
    
    currentRow--;
    map[currentRow - 1][currentColumn - 1] = 'C';
    map[currentRow][currentColumn - 1] = '*';

}

void moveSouth  (int &currentRow, int &currentColumn, char map[][COLUMNS]) {}
void moveEast   (int &currentRow, int &currentColumn, char map[][COLUMNS]) {}
void moveWest   (int &currentRow, int &currentColumn, char map[][COLUMNS]) {}

int currentRowPosition(int map[][COLUMNS]) {
    for(int row = 0; row < ROWS; row++) {
        for(int column = 0; column < COLUMNS; column++) {
            if(map[row][column] == 'C') return row;
        }
    }
}

int currentColumnPosition(int map[][COLUMNS]) {
    for(int row = 0; row < ROWS; row++) {
        for(int column = 0; column < COLUMNS; column++) {
            if(map[row][column] == 'C') return column;
        }
    }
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