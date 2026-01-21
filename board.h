#ifndef BOARD_H
#define BOARD_H

#include <vector>

void initializeBoard(std::vector<std::vector<int>>& board, int rows, int cols, int q);
void printBoard(const std::vector<std::vector<int>>& board, int q);
void updateBoard(std::vector<std::vector<int>>& board, int q, int k1, int k2, int g);

#endif
