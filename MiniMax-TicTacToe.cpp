#include <bits/stdc++.h>
using namespace std;

char player = 'O', ai = 'X';

bool isMovesLeft(vector<vector<char>>& board) {
    for (auto& row : board)
        for (auto cell : row)
            if (cell == '_')
                return true;
    return false;
}

int evaluate(vector<vector<char>>& b) {
    // Checking for Rows for X or O victory.
    for (int row = 0; row < 3; row++) {
        if (b[row][0] == b[row][1] && b[row][1] == b[row][2]) {
            if (b[row][0] == ai)
                return +10;
            else if (b[row][0] == player)
                return -10;
        }
    }

    // Checking for Columns
    for (int col = 0; col < 3; col++) {
        if (b[0][col] == b[1][col] && b[1][col] == b[2][col]) {
            if (b[0][col] == ai)
                return +10;
            else if (b[0][col] == player)
                return -10;
        }
    }

    // Checking Diagonals
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == ai)
            return +10;
        else if (b[0][0] == player)
            return -10;
    }
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == ai)
            return +10;
        else if (b[0][2] == player)
            return -10;
    }

    // Otherwise no winner
    return 0;
}

int minimax(vector<vector<char>>& board, int depth, bool isMax) {
    int score = evaluate(board);

    // If AI has won
    if (score == 10)
        return score - depth; // prefer quicker wins

    // If player has won
    if (score == -10)
        return score + depth; // prefer slower losses

    // If no moves left (draw)
    if (!isMovesLeft(board))
        return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = ai;
                    best = max(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = player;
                    best = min(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    }
}

pair<int, int> findBestMove(vector<vector<char>>& board) {
    int bestVal = -1000;
    pair<int, int> bestMove = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = ai;
                int moveVal = minimax(board, 0, false);
                board[i][j] = '_';

                if (moveVal > bestVal) {
                    bestMove = {i, j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

void printBoard(vector<vector<char>>& board) {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << "\n";
}

bool checkWin(vector<vector<char>>& board, char ch) {
    return evaluate(board) == (ch == ai ? 10 : -10);
}

int main() {
    vector<vector<char>> board(3, vector<char>(3, '_'));
    cout << "Tic Tac Toe Game (You: O, AI: X)\n";
    printBoard(board);

    while (true) {
        int x, y;
        cout << "Enter your move (row[1-3] col[1-3]): ";
        cin >> x >> y;
        x--, y--;

        if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != '_') {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        board[x][y] = player;
        printBoard(board);

        if (checkWin(board, player)) {
            cout << "You win! 🎉\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "It's a draw! 🤝\n";
            break;
        }

        cout << "AI is thinking...\n";
        pair<int, int> bestMove = findBestMove(board);
        board[bestMove.first][bestMove.second] = ai;
        printBoard(board);

        if (checkWin(board, ai)) {
            cout << "AI wins! 💀\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "It's a draw! 🤝\n";
            break;
        }
    }
}

