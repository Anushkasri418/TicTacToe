#include <stdio.h>

// Function to print the Tic Tac Toe board
void printBoard(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

// Function to check if someone has won
int checkWin(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        // Check rows and columns
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' '))
            return 1;
        if ((board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' '))
            return 1;
    }

    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' '))
        return 1;
    if ((board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' '))
        return 1;

    return 0;
}

// Function to check if the board is full (for draw)
int isFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

// Function to make a move
void makeMove(char board[3][3], char symbol) {
    int pos;
    printf("Player %c, enter your position (1-9): ", symbol);
    scanf("%d", &pos);

    if (pos < 1 || pos > 9) {
        printf("Invalid position! Try again.\n");
        makeMove(board, symbol);
        return;
    }

    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    if (board[row][col] == ' ') {
        board[row][col] = symbol;
    } else {
        printf("Position already taken! Try again.\n");
        makeMove(board, symbol);
    }
}

int main() {
    char board[3][3] = { {' ', ' ', ' '},
                         {' ', ' ', ' '},
                         {' ', ' ', ' '} };

    char currentPlayer = 'X';
    int gameOver = 0;

    printf("\nWelcome to Tic Tac Toe!\n");
    printf("Positions are numbered like this:\n");
    printf(" 1 | 2 | 3 \n");
    printf("---|---|---\n");
    printf(" 4 | 5 | 6 \n");
    printf("---|---|---\n");
    printf(" 7 | 8 | 9 \n\n");

    while (!gameOver) {
        printBoard(board);
        makeMove(board, currentPlayer);

        if (checkWin(board)) {
            printBoard(board);
            printf("🎉 Player %c wins! 🎉\n", currentPlayer);
            gameOver = 1;
        } 
        else if (isFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            gameOver = 1;
        } 
        else {
            // Switch turns
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    printf("Game Over. Thanks for playing!\n");
    return 0;
}
