#include <iostream>

using namespace std;

const int N = 9;

void readBoard(int board[9][9]){
    for(int i = 0; i < N; ++i) 
        for(int j = 0; j < N; ++j) 
            cin >> board[i][j];
}

void printBoard(int board[9][9]){
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < N; ++j) 
            cout << board[i][j] << ' ';
        cout << '\n';
    }
}

bool isValid(int board[9][9], int row, int col, int num){
    for(int i = 0; i < N; ++i) {
        if(board[i][col] == num) return false;
        if(board[row][i] == num) return false;
    }
    
    if(0 <= row && row <= 2) {
        if(0 <= col && col <= 2) {
            for(int i = 0; i <= 2; ++i)
                for(int j = 0; j <= 2; ++j) 
                    if(board[i][j] == num) return false;
        } 
        if(3 <= col && col <= 5) {
            for(int i = 0; i <= 2; ++i)
                for(int j = 3; j <= 5; ++j) 
                    if(board[i][j] == num) return false;
        }
        if(6 <= col && col <= 8) {
            for(int i = 0; i <= 2; ++i)
                for(int j = 6; j <= 8; ++j) 
                    if(board[i][j] == num) return false;
        }
    }
    if(3 <= row && row <= 5) {
        if(0 <= col && col <= 2) {
            for(int i = 3; i <= 5; ++i)
                for(int j = 0; j <= 2; ++j) 
                    if(board[i][j] == num) return false;
        } 
        if(3 <= col && col <= 5) {
            for(int i = 3; i <= 5; ++i)
                for(int j = 3; j <= 5; ++j) 
                    if(board[i][j] == num) return false;
        }
        if(6 <= col && col <= 8) {
            for(int i = 3; i <= 5; ++i)
                for(int j = 6; j <= 8; ++j) 
                    if(board[i][j] == num) return false;
        }
    }
    if(6 <= row && row <= 8) {
        if(0 <= col && col <= 2) {
            for(int i = 6; i <= 8; ++i)
                for(int j = 0; j <= 2; ++j) 
                    if(board[i][j] == num) return false;
        } 
        if(3 <= col && col <= 5) {
            for(int i = 6; i <= 8; ++i)
                for(int j = 3; j <= 5; ++j) 
                    if(board[i][j] == num) return false;
        }
        if(6 <= col && col <= 8) {
            for(int i = 6; i <= 8; ++i)
                for(int j = 6; j <= 8; ++j) 
                    if(board[i][j] == num) return false;
        }
    }

    return true;

}

bool solve(int board[9][9], int row = 0, int col = 0){
    if(row == N) return 1;
    if(col == N) return solve(board, row+1, 0);

    if(board[row][col] != 0) return solve(board, row, col+1);

    for(int k = 1; k <= 9; ++k){
        if(isValid(board, row, col, k)){
            board[row][col] = k;
            if(solve(board, row, col+1)) return true;
            board[row][col] = 0;
        }           
    }

    return false;
}

bool checkBoard(int board[9][9]) {
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < N; ++j) {
            if(board[i][j] != 0) {
                int temp = board[i][j];
                board[i][j] = 0;
                if(!isValid(board, i, j, temp)) return false;
                board[i][j] = temp;
            }
        }
    }
    return true;
}

int main() {
    int board[9][9];
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    readBoard(board);
    
    if(!checkBoard(board)) {
        cout << "No solution exists\n";
        return 0;
    }

    if (solve(board))
        printBoard(board);
    else
        cout << "No solution exists\n";

    
    return 0;
}