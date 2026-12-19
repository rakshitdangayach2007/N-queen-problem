#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int n, col[10]; // settings the board
bool used[10], found = false;
long ops = 0; // represents total number of operations

// Checking the conditions
bool safe() {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ops++;
            if (abs(col[i] - col[j]) == abs(i - j))
                return false;
        }
    }
    return true;
}

// printing the board
void print() {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            printf("%c ", (col[r] == c) ? 'Q' : '.');
        }
        printf("\n");
    }
}

// tries queen's placement
void solve(int r) {
    if (found) return;

    if (r == n) {
        if (safe()) {
            print();
            found = true;
        }
        return;
    }

    for (int c = 0; c < n; c++) {
        if (!used[c]) {
            ops++;
            used[c] = true;
            col[r] = c;
            solve(r + 1);
            used[c] = false;
        }
    }
}

int main() {
    printf("Enter N: ");
    scanf("%d", &n);

    solve(0);

    if (!found)
        printf("No solution\n");

    printf("Operations: %ld\n", ops);

    return 0;
}