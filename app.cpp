#include <iostream>

using namespace std;

int main() {
    // -----| Constants |-----
    const int ROWS = 8, COLUMNS = 8;

    // -----| Variables |-----
    string username = "demo", password = "CCS120";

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

    // -----| Map Column Header |-----
    cout << "    1  2  3  4  5  6  7  8"
         << endl
         << "    +---------------------+"
         << endl;
    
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