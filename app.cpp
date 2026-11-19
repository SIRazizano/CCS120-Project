#include <iostream>
using namespace std;

// ----| Global Variables |----
const int ROWS = 8, COLUMNS = 8;

void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]);

int main() {
    // -----| Constants |-----


    // -----| Variables & Arrays |-----
    string username = "demo", password = "ccs120";
    string usernameInput, passwordInput;
    int choice, startRow, startColumn;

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
    // Prompt choice
    cout << "Enter choice (1-7): ";
    cin >> choice;

    switch(choice) {
        case 1: {
            do {
                cout << "Enter starting position (row column): ";
                cin >> startRow >> startColumn;
                if(map[startRow - 1][startColumn - 1] == '#') {
                    cout << "Cell blocked, choose a valid, dotted cell." << endl;
                    continue; 
                }
                else if(startRow < 0 || startColumn < 0) {
                    cout << "Invalid cell. Try again.";
                    continue;
                }
            } while(map[startRow - 1][startColumn - 1] == '#');
            break;
        }
        case 2: {

            break;
        }
        case 3: {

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

    // -----| Map Column Header |-----
    cout << "    1 2 3 4 5 6 7 8 "    << endl
         << "  +-----------------+"   << endl;
    
    // -----| Map Generation |-----
    generateMap(ROWS, COLUMNS, map);
}


// =========================| Functions |=========================

void generateMap(int rowLimit, int columnLimit, char map[][COLUMNS]) {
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