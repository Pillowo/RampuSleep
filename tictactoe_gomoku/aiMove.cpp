#include "aiMove.h"
#include <algorithm>

int minimax(std::vector<char>& board, int N, int winLen, int lastMove, int depth, bool isMaximizing) {
    char winner = checkWinner(board, N, winLen, lastMove / N, lastMove % N);
    constexpr int winscore = 1000000;
    constexpr int besty    = 10000000;
    if (winner == 'O') return winscore - depth; // AI 贏，步數越少分數越高
    if (winner == 'X') return depth - winscore; // 玩家贏，AI 盡量拖延
    if (isDraw(board)) return 0;                // 平手
    int maxDepth = 2; // 設定最大深度，避免過深的遞迴,白話：ai太强，需要限制深度，否則沒機會贏
    if (depth >= maxDepth) {
    return 0;
    }
    if (isMaximizing) {
        int best = -besty;
        for (int i = 0; i < N * N; ++i) {
            if (board[i] == ' ') {
                board[i] = 'O';
                best = std::max(best, minimax(board, N, winLen, i, depth + 1, false));
                board[i] = ' ';
            }
        }
        return best;
    } else {
        int best = besty;
        for (int i = 0; i < N * N; ++i) {
            if (board[i] == ' ') {
                board[i] = 'X';
                best = std::min(best, minimax(board, N, winLen, i, depth + 1, true));
                board[i] = ' ';
            }
        }
        return best;
    }
}

int findBestMove(std::vector<char>& board, int N, int winLen) {
    int bestVal = -10000000;
    int bestMove = -1;

    for (int i = 0; i < N * N; ++i) {
        if (board[i] == ' ') {
            board[i] = 'O';
            int moveVal = minimax(board, N, winLen, i, 0, false);
            board[i] = ' ';

            if (moveVal > bestVal) {
                bestMove = i;
                bestVal = moveVal;
            }
        }
    }
    return bestMove;
}
