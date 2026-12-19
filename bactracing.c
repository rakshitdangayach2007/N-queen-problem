/* N-Queen Problem using Backtracking */

#include <stdio.h>

#define MAX 10

int board[MAX][MAX];   // 0 = empty, 1 = queen
int n;
int count = 0;

// Function to check whether placing a queen is safe
int isSafe(int row, int col)
{
    int i, j;

    // Check same column
    for (i = 0; i < row; i++)
    {
        if (board[i][col] == 1)
            return 0;
    }

    // Check upper-left diagonal
    for (i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 1)
            return 0;
    }

    // Check upper-right diagonal
    for (i = row - 1, j = col + 1;
         i >= 0 && j < n; i--, j++)
    {
        if (board[i][j] == 1)
            return 0;
    }

    return 1;
}

// Function to print the chessboard
void printBoard()
{
    int i, j;

    printf("\nSolution %d:\n", count);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (board[i][j] == 1)
                printf("Q ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

// Function to solve N-Queen using Backtracking
void solve(int row)
{
    int col;

    // Base condition
    if (row == n)
    {
        count++;
        printBoard();
        return;
    }

    // Try every column
    for (col = 0; col < n; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;  // Place queen

            solve(row + 1);       // Move to next row

            board[row][col] = 0;  // Backtracking
        }
    }
}

// Main function
int main()
{
    printf("Enter number of queens (1 to %d): ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid input\n");
        return 0;
    }

    solve(0);

    if (count == 0)
        printf("\nNo solution exists\n");
    else
        printf("\nTotal solutions = %d\n", count);

    return 0;
}