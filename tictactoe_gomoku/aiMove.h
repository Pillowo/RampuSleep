#pragma once
#include <vector>

char checkWinner(const std::vector<char>& board, int N, int winLen, int row, int col);
bool isDraw(const std::vector<char>& board);

int minimax(std::vector<char>& board, int N, int winLen, int lastMove, int depth, bool isMaximizing);
int findBestMove(std::vector<char>& board, int N, int winLen);
