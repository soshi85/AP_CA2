#include<iostream>

using namespace std;

const int N = 8;

void ReadBoard(char board[N][N]){
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < N; ++j){
            char c;
            cin >> c;
            board[i][j] = c;
        }
    }
}

bool checkLU(int queens[N], int row, int col, char board[N][N]){
    bool ans = 1;
    while(0 < row && row < N && 0 < col && col < N){
        ans &= (queens[--row] == --col ? 0 : 1);
    }   
    return ans;
}

bool checkRU(int queens[N], int row, int col, char board[N][N]){
    bool ans = 1;
    while(0 < row && row < N && col < N-1){
        ans &= (queens[--row] == ++col ? 0 : 1);
    }   
    return ans;
}

bool isSafe(int queens[N], int row, int col, char board[N][N]){
    if(board[row][col] == '*') return false;

    for(int i = 0; i < row; ++i) {
        if(queens[i] == col) return false;
    }

    bool check = 1;

    return (check && checkLU(queens, row, col, board) && checkRU(queens, row, col, board));

}

int solve(int queens[N], int row, char board[N][N]){
    int ans = 0;

    if(row == N) return 1;
    
    for(int i = 0; i < N; ++i) {
        if(isSafe(queens, row, i, board)){
            queens[row] = i;
            ans += solve(queens, row+1, board);
            queens[row] = 0;
        }
    }

    return ans;

}

int main() {
    char board[N][N];
    ReadBoard(board);

    int queens[N] = {0};
    int totalSolutions = solve(queens, 0, board);

    cout << totalSolutions << endl;
    return 0;
}
