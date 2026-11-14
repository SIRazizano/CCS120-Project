#include <iostream>

using namespace std;

int main() {
    // -----| Constants |-----
    const int ROWS = 8, COLUMNS = 8;

    // -----| Variables |-----
    int map[ROWS][COLUMNS];

    // -----| Map Column Header |-----
    cout << "    1  2  3  4  5  6  7  8"
         << endl
         << "    +---------------------+"
         << endl;
    
    // ----| Map Generating |----
    for(int row = 1; row <= ROWS; row++) {
        cout << row << " | ";   // Map Row Header
        for(int column = 1; column <= COLUMNS; column++) {
            if(column != COLUMNS) cout << ".  ";
            else cout << ".";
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