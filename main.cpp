#include <iostream>
using namespace std;

constexpr int SIZE = 9;

void printBoard(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {

        if (r % 3 == 0)
            cout << "+-------+-------+-------+\n";

        for (int c = 0; c < SIZE; c++) {
            if (c % 3 == 0) cout << "| ";

            if (board[r][c] == 0)
                cout << ". ";
            else
                cout << board[r][c] << " ";
        }
        cout << "|\n";
    }
    cout << "+-------+-------+-------+\n";
}

bool findEmpty(int board[SIZE][SIZE], int &row, int &col) {
    for (row = 0; row < SIZE; row++)
        for (col = 0; col < SIZE; col++)
            if (board[row][col] == 0)
                return true;
    return false;
}

bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {

    for (int c = 0; c < SIZE; c++)
        if (board[row][c] == num) return false;

    for (int r = 0; r < SIZE; r++)
        if (board[r][col] == num) return false;

    int boxRow = row - row % 3;
    int boxCol = col - col % 3;

    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[boxRow + r][boxCol + c] == num)
                return false;

    return true;
}

bool solveSudoku(int board[SIZE][SIZE]) {

    int row, col;

    if (!findEmpty(board, row, col))
        return true;

    for (int num = 1; num <= 9; num++) {

        if (isSafe(board, row, col, num)) {
            board[row][col] = num;

            if (solveSudoku(board))
                return true;

            board[row][col] = 0;
        }
    }
    return false;
}

int main() {
    cout << "CS-232 Exam: Sudoku Solver\n\n";

    int board[SIZE][SIZE] = {
        {0,0,0, 2,6,0, 7,0,1},
        {6,8,0, 0,7,0, 0,9,0},
        {1,9,0, 0,0,4, 5,0,0},

        {8,2,0, 1,0,0, 0,4,0},
        {0,0,4, 6,0,2, 9,0,0},
        {0,5,0, 0,0,3, 0,2,8},

        {0,0,9, 3,0,0, 0,7,4},
        {0,4,0, 0,5,0, 0,3,6},
        {7,0,3, 0,1,8, 0,0,0}
    };

    cout << "Unsolved puzzle:\n";
    printBoard(board);
    cout << "\n";

    solveSudoku(board);

    cout << "Solved puzzle:\n";
    printBoard(board);

    return 0;
}