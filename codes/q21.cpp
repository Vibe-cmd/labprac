#include <iostream>
#include <string>
using namespace std;

const int NP = 3, NS = 6, MAXD = 15;
string project[NP] = {"AI Chatbot", "Web Portal", "IoT System"};
string student[NS] = {"Amit", "Bhavna", "Chetan", "Divya", "Esha", "Farhan"};
string skills[NS] = {"PY ML", "WEB DB", "PY", "ML", "HW C", "WEB C"};
string need[NP][2] = {{"PY", "ML"}, {"WEB", "DB"}, {"HW", "C"}};

int domA[NP][MAXD], domB[NP][MAXD], domSize[NP];
int choice[NP];
bool used[NS];

bool has(int s, string sk) {
    return (" " + skills[s] + " ").find(" " + sk + " ") != string::npos;
}

bool covers(int p, int a, int b) {
    for (int k = 0; k < 2; k++)
        if (!has(a, need[p][k]) && !has(b, need[p][k])) return false;
    return true;
}

bool solve(int p) {
    if (p == NP) return true;
    for (int i = 0; i < domSize[p]; i++) {
        int a = domA[p][i], b = domB[p][i];
        if (!used[a] && !used[b]) {
            used[a] = used[b] = true;
            choice[p] = i;
            if (solve(p + 1)) return true;
            used[a] = used[b] = false;
        }
    }
    return false;
}

int main() {
    for (int p = 0; p < NP; p++) {
        domSize[p] = 0;
        cout << project[p] << " eligible groups : ";
        for (int a = 0; a < NS; a++)
            for (int b = a + 1; b < NS; b++)
                if (covers(p, a, b)) {
                    domA[p][domSize[p]] = a;
                    domB[p][domSize[p]] = b;
                    domSize[p]++;
                    cout << "{" << student[a] << "," << student[b] << "} ";
                }
        cout << "\n";
    }

    if (!solve(0)) {
        cout << "No valid allocation\n";
        return 0;
    }

    cout << "\nProject Allocation :\n";
    for (int p = 0; p < NP; p++) {
        int a = domA[p][choice[p]], b = domB[p][choice[p]];
        cout << "  " << project[p] << " -> " << student[a] << " (" << skills[a]
             << "), " << student[b] << " (" << skills[b] << ")\n";
    }
    return 0;
}

// ============================ EXPLANATION ============================
// Variables  : the 3 projects.
// Domains    : eligible student groups (pairs of students). A pair is
//              eligible for a project only if together they have all the
//              skills that project needs, so the skill constraint is applied
//              while building the domains.
// Constraint : a student can be in only one project (used[] array).
// solve() picks a group for each project in turn (backtracking). If both
// students of a group are still free, they are marked as used and the next
// project is solved; on failure they are freed again and the next group is
// tried. The final allocation lists each project with its students and skills.
//
// ============================ VIVA QUESTIONS ============================
// Q1. What are the variables and domains?
//     Projects; groups of two students who together cover the required skills.
// Q2. How is the "required skills" constraint enforced?
//     covers() checks every needed skill is present in at least one member.
// Q3. How is "one project per student" enforced?
//     The used[] array; a group is allowed only if both members are free.
// Q4. Why are domains built in advance?
//     It applies the skill constraint once and shrinks the search space.
// Q5. What type of constraint is "no student in two projects"?
//     An all-different style constraint over students across projects.
// Q6. What is backtracking here?
//     If a later project cannot be staffed, earlier choices are undone and changed.
// Q7. How does has() check a skill?
//     It searches for the skill word inside the student's skill string.
// Q8. What is the worst-case complexity?
//     O(d^p) where d = number of eligible groups and p = number of projects.
// Q9. How would you allow groups of 3?
//     Use three nested loops while building domains and a triple as the value.
// Q10. Which heuristic helps most here?
//     MRV: staff the project with the fewest eligible groups first.
// Q11. Is the allocation unique?
//     Not necessarily; other valid allocations may exist.
// Q12. What is an inconsistent assignment?
//     One where a student appears in two projects or a skill is missing.
// Q13. How would you maximise total skill match?
//     Add scores to groups and use branch and bound to find the best allocation.
// Q14. What is the difference between CSP and COP?
//     CSP finds any feasible solution; COP (optimisation) finds the best one.
// Q15. Real-life use of this?
//     Team formation, task assignment, course project allocation.
// Q16. What happens if a project has an empty domain?
//     No solution is possible; backtracking fails immediately for that project.
