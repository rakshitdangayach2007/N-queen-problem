// N-Queen using backtacking and Forward Checking
#include <stdio.h>
#define MAX 20       // largest board can be of 20 X 20
int queens[MAX];          // queens[row] = column of the queen in that row 
int blocked[MAX][MAX];    // blocked[r][c] > 0 means cell (r,c) is attacked 
int n;                    // board size, taken from the user
int count = 0;            //number of solutions found 
int calls = 0;            //how many times solve() was called 

// change = +1 when placing a queen, -1 when removing it 
void update(int row, int col, int change)
{
    int r, d;                         // r -> row currently being checked
    for (r = row + 1; r < n; r++)
    {
        d = r - row;                  // d-> distance btw queens row and current row
        blocked[r][col] += change;          // same column 
        if (col + d < n)
            blocked[r][col + d] += change;  // right diagonal 
        if (col - d >= 0)
            blocked[r][col - d] += change;  //left diagonal 
    }
}

//Forward check: returns 0 if some later row has no free cell left 
int rows_have_space(int row){
    int r, c, free_cell;
    for (r = row + 1; r < n; r++){
        free_cell = 0;  // initially we assume no free cell is available
        for (c = 0; c < n; c++){
            if (blocked[r][c] == 0)
                free_cell = 1;
        }
        if (free_cell == 0)   return 0;
    }
    return 1;
}

void print_board(){
    int r, c;
    for (r = 0; r < n; r++)
    {
        for (c = 0; c < n; c++)
        {
            if (queens[r] == c)
                printf("Q ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}
void solve(int row){
    int col;
    calls++;
    if (row == n){                     // all queens placed
        count++;
        if (count == 1)                     //print only the first solution 
            print_board();
        return;
    }

    for (col = 0; col < n; col++){
        if (blocked[row][col] == 0){        // cell is free 
            queens[row] = col;              // place queen
            update(row, col, 1);            // block attacked cells 
            if (rows_have_space(row))       // forward checking 
                solve(row + 1);
            update(row, col, -1);           
        }
    }
}

int main(){
    printf("Enter the value of n (1 to %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX){
        printf("Invalid n. Please enter between 1 and %d\n", MAX);
        return 0;
    }
    solve(0);
    printf("Total solutions = %d\n", count);
    printf("Function calls  = %d\n", calls);
    return 0;
}