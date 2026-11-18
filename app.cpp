#include <iostream>

using namespace std;

int main() {
    // -----| Constants |-----
    const int ROWS = 8, COLUMNS = 8;

    // -----| Variables |-----
    string username = "demo", password = "ccs120";
    string usernameInput, passwordInput;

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

    cout << "Login successful. Welcome" << username << "!" << endl;

    //              ----------| Menu |----------
    cout << "=============== MAIN MENU ===============" << endl
         << " 1. Set start and destination"             << endl
         << " 2. Show map"                              << endl
         << " 3. Move courier (N/S/E/W)"                << endl
         << " 4. Route history and counts"              << endl
         << " 5. Undo last move"                        << endl
         << " 6. Restart route"                         << endl
         << " 7. Exit"                                  << endl
         << "=========================================" << endl;


    // -----| Map Column Header |-----
    cout << "\t1  2  3  4  5  6  7  8"    << endl
         << "\t+---------------------+"   << endl;
    
    // -----| Map Generation |-----
    for(int row = 0; row < ROWS; row++) {
        // -----| Row |-----
        cout << row + 1 << " | ";

        // -----| Column |-----
        for(int column = 0; column < COLUMNS; column++) {
            cout << map[row][column];
            if(column != COLUMNS) cout << " ";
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