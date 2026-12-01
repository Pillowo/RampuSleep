#include <vector>
#include <iostream>
#include <limits>
#include "aiMove.h" // Assuming aiMove.cpp contains the minimax and findBestMove functions
using namespace std;

char checkWinner(const std::vector<char>& board, int N, int winLen, int row, int col) {
    auto inBounds = [N](int r, int c) {
        return r >= 0 && r < N && c >= 0 && c < N;
    };

    if (!inBounds(row, col)) return ' ';
    const char player = board[row * N + col];
    if (player == ' ') return ' ';

    auto countDir = [&](int dr, int dc) {
        int count = 0;
        for (int r = row + dr, c = col + dc; inBounds(r, c); r += dr, c += dc) {
            if(board[r * N + c] != player) break;
            ++count;
        }
        return count;
    };

    constexpr int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (const auto& [dr, dc] : dirs) {
        if (1 + countDir(dr, dc) + countDir(-dr, -dc) >= winLen) {
            return player;
        }
    }

    return ' ';
}

bool isDraw(const vector<char>& board) {
    for (char c : board) {
        if (c == ' ') return false;
    }
    return true;   //可優化，做一個倒數步數計數器
}

bool gameover(const vector<char>& board, int N, int winLen, int row, int col) {
    return checkWinner(board, N, winLen, row, col) != ' ' || isDraw(board);
}

void printDivider(int N) {
    for (int c = 0; c < N; ++c) {
        std::cout << "+---";
    }
    std::cout << "+\n";
}

void printBoard(const vector<char>& board, int N) {
    cout << '\n';
    printDivider(N);
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            cout << "| " << board[r * N + c] << " ";
        }
        cout << "|\n";
        printDivider(N);
    }
}

int input(int bSize, vector<char>& board) {
    int move;
    while (true) {
        cout << "Player X (0-" << bSize - 1 << "): ";
        if (!(cin >> move)) {
            if (cin.eof()) return -1;
            cout << "Invalid input\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (move >= 0 && move < bSize && board[move] == ' ') {
            board[move] = 'X';
            return move;
        }
        cout << "Invalid move\n";
    }
}

int main() {
    int N = 3, winLen = 3, bSize = N * N;
    vector<char> board(bSize, ' ');
    int row = -1, col = -1;

    printBoard(board, N);
    while (true) {
        int move = input(bSize, board);
        if (move == -1) return 0;
        row = move / N;
        col = move % N;
        printBoard(board, N);
        if (gameover(board, N, winLen, row, col)) {
            if (checkWinner(board, N, winLen, row, col)== 'X')
                cout << "Player wins!\n";
            else
                cout << "Draw!\n";
            break;
        }
        //ai turn
        cout << "電腦思考中...\n";
        int aiMove = findBestMove(board, N, winLen);
        board[aiMove] = 'O';
        printBoard(board, N);
        if (gameover(board, N, winLen, aiMove / N, aiMove % N)) {
            if (checkWinner(board, N, winLen, aiMove / N, aiMove % N)=='O')
                cout << "Computer wins!\n";
            else
                cout << "Draw!\n";
            break;
        }
    }
    return 0;
}