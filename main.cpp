#include "board.h"
#include <chrono>
#include <thread>
#include <iostream>
using namespace std;

int getIntInRange(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min || value > max) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Nie ladnie podaj liczbê w zakresie [" << min << " - " << max << "]." << endl;
        }
        else {
            return value;
        }
    }
}

int main() {
    int rows = 20;
    int cols = 40;

    int q = getIntInRange("Podaj q (2-250): ", 2, 250);
    int k1 = getIntInRange("Podaj k1 (1-8): ", 1, 8);
    int k2 = getIntInRange("Podaj k2 (1-8): ", 1, 8);
    int g = getIntInRange("Podaj g (0-100): ", 0, 100);

    int iterations = getIntInRange("Podaj liczbê iteracji (1-1000): ", 1, 1000);

    vector<vector<int>> board;

    initializeBoard(board, rows, cols, q);

    for (int t = 0; t < iterations; ++t) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        system("cls");
        cout << "Iteracja: " << t + 1 << endl;
        printBoard(board, q);
        updateBoard(board, q, k1, k2, g);
    }

    return 0;
}
