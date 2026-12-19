// N-Queen using Arc Consistency (AC-3) + Backtracking
#include <stdio.h>

#define MAX 10
#define QSIZE (MAX * MAX + 1)

int N;
int domain[MAX][MAX];   // domain[r][c] = 1 means row r can still use column c
int board[MAX];         // board[r] = column chosen for row r
int solutions = 0;

// circular queue of arcs (i, j)
int qi[QSIZE], qj[QSIZE];
int inQ[MAX][MAX];      // 1 if arc (i, j) is already in the queue
int front = 0, rear = 0, count = 0;

void makeEmptyQueue() {
    int i, j;
    front = 0;
    rear = 0;
    count = 0;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            inQ[i][j] = 0;
        }
    }
}

int isEmpty() {
    return count == 0;
}

int isFull() {
    return count == QSIZE;
}

void enqueue(int i, int j) {
    if (isFull()) {
        printf("Queue overflow\n");
        return;
    }
    qi[rear] = i;
    qj[rear] = j;
    rear = (rear + 1) % QSIZE;
    count++;
    inQ[i][j] = 1;
}

void dequeue(int *i, int *j) {
    if (isEmpty()) {
        printf("Queue underflow\n");
        return;
    }
    *i = qi[front];
    *j = qj[front];
    front = (front + 1) % QSIZE;
    count--;
    inQ[*i][*j] = 0;
}

// returns 1 if queens at (i, a) and (j, b) do not attack each other
int isCompatible(int i, int a, int j, int b) {
    int colDiff = a - b;
    int rowDiff = i - j;

    if (colDiff < 0) {
        colDiff = -colDiff;
    }
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }

    if (a == b) {
        return 0;   // same column
    }
    if (colDiff == rowDiff) {
        return 0;   // same diagonal
    }
    return 1;
}
 
// number of columns still allowed for row r
int domainSize(int r) {
    int c, size = 0;
    for (c = 0; c < N; c++) {
        if (domain[r][c] == 1) {
            size++;
        }
    }
    return size;
}

// remove values of row i that have no support in row j
// returns 1 if something was removed, else 0
int revise(int i, int j) {
    int v, w, found, removed = 0;

    for (v = 0; v < N; v++) {
        if (domain[i][v] == 1) {
            found = 0;
            for (w = 0; w < N; w++) {
                if (domain[j][w] == 1 && isCompatible(i, v, j, w)) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                domain[i][v] = 0;
                removed = 1;
            }
        }
    }
    return removed;
}

// AC-3: returns 1 if all domains are non-empty, 0 if some domain becomes empty
int ac3() {
    int i, j, k;

    makeEmptyQueue();

    // put all arcs in the queue
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i != j) {
                enqueue(i, j);
            }
        }
    }

    while (!isEmpty()) {
        dequeue(&i, &j);
        if (revise(i, j)) {
            if (domainSize(i) == 0) {
                return 0;
            }
            // domain of i changed, so recheck the arcs pointing to i
            for (k = 0; k < N; k++) {
                if (k != i && k != j && inQ[k][i] == 0) {
                    enqueue(k, i);
                }
            }
        }
    }
    return 1;
}

void copyDomain(int from[MAX][MAX], int to[MAX][MAX]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            to[i][j] = from[i][j];
        }
    }
}

void printBoard() {
    int r, c;
    for (r = 0; r < N; r++) {
        for (c = 0; c < N; c++) {
            if (board[r] == c) {
                printf("Q ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

// place a queen in each row, run AC-3 after every placement
void solve(int row) {
    int c, r;
    int saved[MAX][MAX];

    // all rows are filled
    if (row == N) {
        solutions++;
        if (solutions == 1) {
            printf("First solution:\n");
            printBoard();
        }
        return;
    }

    for (c = 0; c < N; c++) {
        if (domain[row][c] == 1) {
            copyDomain(domain, saved);   // save for backtracking

            // assign: only column c stays in this row
            for (r = 0; r < N; r++) {
                domain[row][r] = 0;
            }
            domain[row][c] = 1;
            board[row] = c;

            if (ac3()) {
                solve(row + 1);
            }

            copyDomain(saved, domain);   // undo
        }
    }
}

int main() {
    int i, j;

    printf("Enter N (1 to %d): ", MAX);
    scanf("%d", &N);

    if (N < 1 || N > MAX) {
        printf("Invalid N\n");
        return 0;
    }

    // at the start every column is allowed for every row
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            domain[i][j] = 1;
        }
    }

    solve(0);
    printf("Total solutions = %d\n", solutions);
    return 0;
}