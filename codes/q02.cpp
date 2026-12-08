#include <iostream>
using namespace std;

const int R = 4, C = 4;
char board[R][C];

void printBoard() {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << board[i][j] << ' ';
        cout << "\n";
    }
    cout << "0 1 2 3\n\n";
}

int dropRow(int col) {
    for (int i = R - 1; i >= 0; i--)
        if (board[i][col] == '.') return i;
    return -1;
}

bool isWin(char p) {
    int dr[4] = {0, 1, 1, 1}, dc[4] = {1, 0, 1, -1};
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            for (int d = 0; d < 4; d++) {
                int k;
                for (k = 0; k < 3; k++) {
                    int r = i + k * dr[d], c = j + k * dc[d];
                    if (r < 0 || r >= R || c < 0 || c >= C || board[r][c] != p) break;
                }
                if (k == 3) return true;
            }
    return false;
}

bool isFull() {
    for (int j = 0; j < C; j++)
        if (board[0][j] == '.') return false;
    return true;
}

int minimax(int depth, bool isMax, int alpha, int beta) {
    if (isWin('X')) return 100 - depth;
    if (isWin('O')) return depth - 100;
    if (isFull()) return 0;

    int best = isMax ? -1000 : 1000;
    for (int j = 0; j < C; j++) {
        int r = dropRow(j);
        if (r == -1) continue;
        board[r][j] = isMax ? 'X' : 'O';
        int val = minimax(depth + 1, !isMax, alpha, beta);
        board[r][j] = '.';
        if (isMax) { best = max(best, val); alpha = max(alpha, best); }
        else { best = min(best, val); beta = min(beta, best); }
        if (beta <= alpha) break;
    }
    return best;
}

int bestMove() {
    int bestVal = -1000, move = -1;
    for (int j = 0; j < C; j++) {
        int r = dropRow(j);
        if (r == -1) continue;
        board[r][j] = 'X';
        int val = minimax(1, false, -1000, 1000);
        board[r][j] = '.';
        cout << "  Column " << j << " -> minimax value " << val << "\n";
        if (val > bestVal) { bestVal = val; move = j; }
    }
    return move;
}

int main() {
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) board[i][j] = '.';

    cout << "Connect-3 : AI = X (MAX), You = O (MIN)\n\n";
    printBoard();
    bool aiTurn = true;

    while (true) {
        int col;
        if (aiTurn) {
            cout << "AI thinking...\n";
            col = bestMove();
            cout << "AI drops in column " << col << "\n";
        } else {
            cout << "Enter column (0-3): ";
            cin >> col;
            if (!cin) return 0;
            if (col < 0 || col >= C || dropRow(col) == -1) {
                cout << "Invalid move\n";
                continue;
            }
        }
        board[dropRow(col)][col] = aiTurn ? 'X' : 'O';
        printBoard();

        if (isWin('X')) { cout << "AI (X) wins!\n"; break; }
        if (isWin('O')) { cout << "You (O) win!\n"; break; }
        if (isFull()) { cout << "Draw!\n"; break; }
        aiTurn = !aiTurn;
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The 4 x 4 board is a char array where '.' is empty. A piece "falls" to the
// lowest empty row of a column (dropRow). isWin() checks every cell in four
// directions (right, down, down-right, down-left) for 3 equal pieces in a line.
// The AI is MAX (X) and the human is MIN (O). minimax() explores the full game
// tree: a win for X scores 100 - depth (faster wins are better), a win for O
// scores depth - 100, a full board scores 0 (draw). MAX picks the largest value
// and MIN the smallest. Alpha-beta pruning cuts branches that cannot change the
// final decision, so the full 4 x 4 tree is searched quickly. bestMove() prints
// the minimax value of every column and drops X in the best one.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What type of game is Connect-3?
//     Two-player, deterministic, zero-sum, turn-based, perfect-information game.
// Q2. What is the Minimax algorithm?
//     A recursive search that assumes MAX maximises and MIN minimises the score.
// Q3. Who is MAX and who is MIN here?
//     The AI with 'X' is MAX; the human with 'O' is MIN.
// Q4. What is a terminal state?
//     A state where someone has won or the board is full (draw).
// Q5. What is the utility function used?
//     +(100 - depth) for X win, (depth - 100) for O win, 0 for draw.
// Q6. Why subtract depth from the score?
//     So the AI prefers quicker wins and delays losses.
// Q7. What does "zero-sum" mean?
//     One player's gain is exactly the other's loss.
// Q8. What is alpha-beta pruning?
//     An optimisation that skips branches that cannot affect the minimax decision.
// Q9. What are alpha and beta?
//     Alpha = best value MAX can guarantee; beta = best value MIN can guarantee.
// Q10. Does alpha-beta change the result of minimax?
//     No, it gives the same move but explores fewer nodes.
// Q11. Time complexity of minimax?
//     O(b^d); with perfect ordering alpha-beta gives O(b^(d/2)).
// Q12. What is the branching factor here?
//     At most 4, one move per non-full column.
// Q13. How is gravity (falling piece) implemented?
//     dropRow() scans a column from the bottom for the first empty cell.
// Q14. How is a win of 3 detected?
//     From each cell, check 3 cells in 4 directions using direction arrays.
// Q15. How would you handle a much larger board?
//     Limit search depth and use a heuristic evaluation function.
// Q16. Is minimax optimal against a non-optimal opponent?
//     It is safe, but may not exploit a weak opponent's mistakes.
// Q17. What is the role of backtracking (board[r][j] = '.')?
//     It undoes a trial move after evaluating it, restoring the board.
