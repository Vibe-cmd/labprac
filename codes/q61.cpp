#include <iostream>
#include <string>
#include <vector>
#include <stack>
using namespace std;

const int NC = 5, SLOTS = 4, ROOMS = 3;
string course[NC] = {"AI", "CN", "DBMS", "OS", "ML"};
string faculty[NC] = {"A", "B", "A", "C", "B"};
int group[NC] = {1, 1, 2, 2, 3};

bool valid(vector<int> &st, int c, int v) {
    int slot = v / ROOMS, room = v % ROOMS;
    for (int o = 0; o < (int)st.size(); o++) {
        int os = st[o] / ROOMS, orm = st[o] % ROOMS;
        if (os != slot) continue;
        if (orm == room || faculty[o] == faculty[c] || group[o] == group[c])
            return false;
    }
    return true;
}

int main() {
    stack< vector<int> > st;
    st.push(vector<int>());
    int expanded = 0;
    vector<int> goal;

    while (!st.empty()) {
        vector<int> cur = st.top();
        st.pop();
        expanded++;

        if ((int)cur.size() == NC) {
            goal = cur;
            break;
        }

        int c = cur.size();
        for (int v = SLOTS * ROOMS - 1; v >= 0; v--)
            if (valid(cur, c, v)) {
                vector<int> next = cur;
                next.push_back(v);
                st.push(next);
            }
    }

    if (goal.empty()) {
        cout << "No valid timetable\n";
        return 0;
    }

    cout << "States expanded by DFS : " << expanded << "\n\n";
    cout << "Timetable :\n";
    for (int s = 0; s < SLOTS; s++) {
        cout << "  Slot " << s + 1 << " : ";
        for (int c = 0; c < NC; c++)
            if (goal[c] / ROOMS == s)
                cout << course[c] << "(Room " << goal[c] % ROOMS + 1 << ", Fac " << faculty[c]
                     << ", G" << group[c] << ")  ";
        cout << "\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// This solves the timetable as a state-space search problem.
// State      : a partial timetable - a list where entry i is the (slot, room)
//              value of course i, encoded as v = slot * ROOMS + room.
// Start state: the empty timetable.
// Successors : all ways to place the next course in a (slot, room) that does
//              not break any rule (room free in that slot, faculty free, group free).
// Goal test  : all 5 courses are placed.
// Depth First Search is implemented with an explicit stack of states. Each pop
// expands one state and pushes its valid children; the first complete state
// popped is a valid timetable. The program prints the number of expanded states
// and the timetable slot by slot.
//
// ============================ VIVA QUESTIONS ============================
// Q1. How is the timetable problem formulated as a search problem?
//     States = partial timetables, actions = place next course, goal = all courses placed.
// Q2. Which search algorithm is used?
//     Depth First Search with an explicit stack.
// Q3. Why DFS and not BFS?
//     All solutions are at the same depth (5); DFS uses far less memory.
// Q4. What constraints are checked?
//     Same room, same faculty or same student group cannot share a slot.
// Q5. Why are children generated only if valid?
//     It prunes invalid partial timetables early.
// Q6. How is (slot, room) stored in one integer?
//     v = slot * ROOMS + room; slot = v / ROOMS, room = v % ROOMS.
// Q7. What is the branching factor?
//     At most SLOTS x ROOMS = 12.
// Q8. What is the maximum depth?
//     5, the number of courses.
// Q9. Why are children pushed in reverse order?
//     So the smallest slot/room is popped first, like recursive DFS.
// Q10. Difference between this search and CSP backtracking?
//     Here states are generic; CSP uses variables, domains and constraint propagation.
// Q11. Is DFS complete here?
//     Yes, the state space is finite and acyclic.
// Q12. Is the solution optimal?
//     Any valid timetable is acceptable; there is no cost to optimise.
// Q13. Time complexity?
//     O(b^d) = O(12^5) in the worst case.
// Q14. How would you get a timetable using fewest slots?
//     Use BFS/UCS with cost = number of slots used, or iterate over slot limits.
// Q15. What does "states expanded" show?
//     How much search effort was needed.
// Q16. Which courses cannot be together and why?
//     AI and CN (Group 1), AI and DBMS (Faculty A), CN and ML (Faculty B), DBMS and OS (Group 2).
