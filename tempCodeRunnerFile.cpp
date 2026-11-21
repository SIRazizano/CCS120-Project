bool validateStartingPosition(int startRow, int startColumn, char map[][COLUMNS]) {
    return map[startRow - 1][startColumn - 1] == '#' 
           && startRow < 0 
           && startColumn < 0;
}
