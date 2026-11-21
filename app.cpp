#include <iostream>
using namespace std;

// ----| Global Variables |----
const int ROWS = 8, COLUMNS = 8;

// ===================| Prototypes |====================
void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]);

// -------------------| Validations |-------------------
bool validateDestination(int destinationRow, int destinationColumn, int startRow, int startColumn, char map[][COLUMNS]);
bool validateStart(int startRow, int startColumn, char map[][COLUMNS]);

// -------------------| Movements |-------------------
void moveNorth(int startRow, int startColumn, char map[][COLUMNS]);
void moveSouth(int startRow, int startColumn, char map[][COLUMNS]);
void moveEast(int startRow, int startColumn, char map[][COLUMNS]);
void moveWest(int startRow, int startColumn, char map[][COLUMNS]);

int main() {
    // -----| Constants |-----
    const int DIRECTION_COLUMNS = 2;

    // -----| Variables & Arrays |-----
    string username = "demo", password = "ccs120";
    string usernameInput, passwordInput;
    int choice, startRow, startColumn, destinationRow, destinationColumn;
    int moveHistory = 0;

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
    cout << "Login successful. Welcome " << username << "!" << endl
                                                            << endl;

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
    
    do{
        // Prompt choice
        cout << "Enter choice (1-7): ";
        cin >> choice;
        switch(choice) {
            case 1: {
                generateMap(ROWS, COLUMNS, map);

                do {
                    cout << "Enter starting position (row column): ";
                    cin >> startRow >> startColumn;

                    if(map[startRow - 1][startColumn - 1] == '#') {
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                        continue; 
                    }
                    else if(startRow < 0 || startColumn < 0) {
                        cout << "Invalid cell. Try again." << endl;
                        continue;
                    }

                } while(validateStart(startRow, startColumn, map));
                
                map[startRow - 1][startColumn - 1] = 'C';

                generateMap(ROWS, COLUMNS, map);

                do {
                    cout << "Enter destination position (row column): ";
                    cin >> destinationRow >> destinationColumn;

                    if(map[destinationRow - 1][destinationColumn - 1] == '#') 
                        cout << "Cell blocked, choose a valid, dotted cell." << endl;
                    else if(destinationRow - 1 < 0 || destinationColumn - 1 < 0) 
                        cout << "Invalid cell. Try again." << endl;
                    else if(map[destinationRow - 1][destinationColumn - 1] == map[startRow][startColumn])
                        cout << "Destination point must be different from starting position!";
                    continue;

                } while(validateDestination(destinationRow, destinationColumn, startRow, startColumn, map));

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

                    cout << "Enter command (N/S/E/W): ";
    
                    switch(movement) {
                        case 'n':
                        case 'N': {
                            moveNorth(startRow, startColumn, map);
                            
                            moveHistory++;
                            break;
                        }
                        case 's':
                        case 'S': {
                            moveSouth(startRow, startColumn, map);
                            break;
                        }
                        case 'e':
                        case 'E': {
                            moveEast(startRow, startColumn, map);
                            break;
                        }
                        case 'w':
                        case 'W': {
                            moveWest(startRow, startColumn, map);
                            break;
                        }
                        default: {
    
                        }
                    }
                } while(map[startRow][startColumn] != map[destinationRow][destinationColumn]);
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

void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]) {
    // --------| Map Column Header |--------
    cout << "    1 2 3 4 5 6 7 8 "    << endl
         << "  +-----------------+"   << endl;


    for(int row = 0; row < rowLimit; row++) {
        // -----| Row |-----
        cout << row + 1 << " | ";

        // -----| Column |-----
        for(int column = 0; column < columnLimit; column++) {
            cout << map[row][column];
            if(column != columnLimit) cout << " ";
        }

        cout << endl;
    }
}

bool validateStart(int startRow, int startColumn, char map[][COLUMNS]) {
    return (map[startRow - 1][startColumn - 1] == '#') 
           || startRow < 0 
           || startColumn < 0;
}

bool validateDestination(int destinationRow, int destinationColumn, int startRow, int startColumn, char map[][COLUMNS]) {
    return  (map[destinationRow][destinationColumn] == '#' && destinationRow < 0) 
            || 
            (destinationColumn < 0 && map[destinationRow - 1][destinationColumn - 1] == map[startRow][startColumn]);
    }

void moveNorth(int startRow, int startColumn, char map[][COLUMNS]) {
    if(startRow - 2 < 0) {
        cout << "Cannot move courier out of vertical bounds. Try again." << endl;
    } else if(map[startRow - 1][startColumn] == '#') {
        cout << "Cell blocked. Try again.";
    }

    map[startRow - 2][startColumn] = 'C';
    map[startRow - 1][startColumn] = '*';
}

void moveSouth(int startRow, int startColumn, char map[][COLUMNS]) {}
void moveEast(int startRow, int startColumn, char map[][COLUMNS]) {}
void moveWest(int startRow, int startColumn, char map[][COLUMNS]) {}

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