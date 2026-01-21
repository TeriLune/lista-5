#include "board.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

const int dx[8] = { -1,-1,-1,0,0,1,1,1 };
const int dy[8] = { -1,0,1,-1,1,-1,0,1 };


string colorForState(int state) {
    switch (state) {
    case 1: return "\033[38;5;232m"; 
    case 2: return "\033[38;5;94m";  
    case 3: return "\033[38;5;34m";  
    case 4: return "\033[38;5;220m"; 
    case 5: return "\033[38;5;208m"; 
    case 6: return "\033[38;5;196m"; 
    case 7: return "\033[38;5;21m";  
    case 8: return "\033[38;5;201m"; 
    case 9: return "\033[38;5;15m";  
    default: return "\033[0m";     
    }
}

void initializeBoard(vector<vector<int>>& board, int rows, int cols, int q) {
    srand(time(NULL));
    board.resize(rows, vector<int>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            board[i][j] = rand() % q + 1;
}

void printBoard(const vector<vector<int>>& board, int q) {
    const char Kolor[] = { ' ','.',':',';','-','+','=','z','Z','X' };
    int rows = board.size();
    int cols = board[0].size();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int val = board[i][j];
            if (val > q) val = q;
            cout << colorForState(val) << Kolor[val - 1] << "\033[0m";
        }
        cout << endl;
    }
}

void updateBoard(vector<vector<int>>& board, int q, int k1, int k2, int g) {
    int rows = board.size();
    int cols = board[0].size();

    vector<vector<int>> oldBoard = board;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int state = oldBoard[i][j];
            int a = 0, b = 0, c = 0;
            int S = state;

            for (int dir = 0; dir < 8; dir++) {
                int ni = i + dx[dir];
                int nj = j + dy[dir];
                if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
                    int neighbor = oldBoard[ni][nj];
                    S += neighbor;
                    if (neighbor >= 2 && neighbor <= q - 1) a++;
                    if (neighbor == q) b++;
                    if (neighbor == 1) c++;
                }
            }

            int newState;
            if (state == q) {
                newState = 1;
            }
            else if (state == 1) {
                newState = (a / k1) + (b / k2) + 1;
            }
            else {
                newState = (S / (9 - c)) + g;
            }

            if (newState > q) newState = q;
            board[i][j] = newState;
        }
    }
}
