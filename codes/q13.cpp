#include <iostream>
using namespace std;

char b[9];

void show() {
    for (int i = 0; i < 9; i++) {
        cout << " " << b[i] << " ";
        if (i % 3 != 2) cout << "|";
        else if (i != 8) cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

char winner() {
    int w[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (int i = 0; i < 8; i++)
        if (b[w[i][0]] != ' ' && b[w[i][0]] == b[w[i][1]] && b[w[i][1]] == b[w[i][2]])
            return b[w[i][0]];
    return ' ';
}

bool full() {
    for (int i = 0; i < 9; i++)
        if (b[i] == ' ') return false;
    return true;
}

int minimax(int depth, bool isMax) {
    char w = winner();
    if (w == 'O') return 10 - depth;
    if (w == 'X') return depth - 10;
    if (full()) return 0;

    int best = isMax ? -100 : 100;
    for (int i = 0; i < 9; i++)
        if (b[i] == ' ') {
            b[i] = isMax ? 'O' : 'X';
            int val = minimax(depth + 1, !isMax);
            b[i] = ' ';
            best = isMax ? max(best, val) : min(best, val);
        }
    return best;
}

int bestMove() {
    int bestVal = -100, move = -1;
    for (int i = 0; i < 9; i++)
        if (b[i] == ' ') {
            b[i] = 'O';
            int val = minimax(1, false);
            b[i] = ' ';
            if (val > bestVal) { bestVal = val; move = i; }
        }
    return move;
}

int main() {
    for (int i = 0; i < 9; i++) b[i] = ' ';
    cout << "You = X, AI = O. Cells are numbered 1 to 9.\n\n";
    show();

    while (true) {
        int pos;
        cout << "Your move (1-9): ";
        cin >> pos;
        if (!cin) return 0;
        if (pos < 1 || pos > 9 || b[pos - 1] != ' ') {
            cout << "Invalid move, try again.\n";
            continue;
        }
        b[pos - 1] = 'X';
        show();
        if (winner() == 'X') { cout << "You win!\n"; break; }
        if (full()) { cout << "Draw!\n"; break; }

        int ai = bestMove();
        b[ai] = 'O';
        cout << "AI plays " << ai + 1 << "\n";
        show();
        if (winner() == 'O') { cout << "AI wins!\n"; break; }
        if (full()) { cout << "Draw!\n"; break; }
    }
    return 0;
}

// ============================ EXPLANATION ============================
// The board is a char array of 9 cells. The human plays X and moves first; the
// AI plays O and is the MAX player. winner() checks the 8 winning lines (3 rows,
// 3 columns, 2 diagonals). minimax() recursively tries every empty cell: on
// MAX's turn it places O and keeps the maximum value, on MIN's turn it places X
// and keeps the minimum value. Terminal scores are +10 - depth for an AI win,
// depth - 10 for a human win and 0 for a draw, so the AI prefers faster wins and
// slower losses. After each trial the cell is cleared (backtracking).
// bestMove() returns the cell with the highest minimax value, so the AI never
// loses: the best the human can get is a draw.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What is the Minimax algorithm?
//     A game-tree search where MAX maximises and MIN minimises the utility.
// Q2. Who is MAX and MIN in this program?
//     AI (O) is MAX, human (X) is MIN.
// Q3. What is the utility of terminal states?
//     +10 - depth (AI win), depth - 10 (human win), 0 (draw).
// Q4. Why use depth in the score?
//     To prefer quicker wins and delay losses.
// Q5. How many winning lines are there?
//     8: 3 rows, 3 columns and 2 diagonals.
// Q6. What is the size of the Tic-Tac-Toe game tree?
//     At most 9! = 362880 move sequences.
// Q7. Can the AI ever lose?
//     No, perfect minimax play guarantees at least a draw.
// Q8. Time complexity of minimax?
//     O(b^m) where b = branching factor and m = maximum depth.
// Q9. Space complexity of minimax?
//     O(b*m) since it is a depth-first search.
// Q10. What is alpha-beta pruning?
//     A technique to skip branches that cannot change the minimax decision.
// Q11. What is a ply?
//     One move by one player (half of a full turn).
// Q12. What is a static evaluation function?
//     A heuristic score used when search stops before terminal states.
// Q13. Why is the board reset after each trial move?
//     Backtracking restores the board so other moves can be tested.
// Q14. What kind of environment is Tic-Tac-Toe?
//     Deterministic, fully observable, turn-taking, zero-sum, discrete.
// Q15. What is the optimal result if both players play perfectly?
//     A draw.
// Q16. How do you validate the human's move?
//     Position must be 1-9 and the cell must be empty.
// Q17. What is the difference between minimax and expectimax?
//     Expectimax uses chance nodes (average values) for random opponents/dice.
