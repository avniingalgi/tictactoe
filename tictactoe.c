//Person 1:Define Structures and Load Questions (File Handling) ---------------------------------
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_LENGTH 100

struct Question {
    char question[200];
    char options[4][50];
    char correct_answer;
};

struct Question questions[MAX_QUESTIONS];

void loadQuestions() {
    FILE *file = fopen("trivia.txt", "r");
    if (file == NULL) {
        printf("Error opening trivia file!\n");
        exit(1);
    }

    char line[200];
    int q_index = 0;
    int opt_index = 0;

    //Person 2: Continue Loading Questions (Parsing File Data) ----------------------------------
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;  // Remove newline

        if (strlen(line) > 0) {
            if (opt_index == 0) {
                strcpy(questions[q_index].question, line);
            }
            else if (opt_index >= 1 && opt_index <= 4) {
                strcpy(questions[q_index].options[opt_index-1], line);
            }
            else {
                questions[q_index].correct_answer = line[0];
                q_index++;
                opt_index = -1;
            }
            opt_index++;
        }
    }
    fclose(file);
}

//Person 3: Display the Board and Check for a Winner -------------------------------------------
void displayBoard(char board[3][3]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
}

int checkWinner(char board[3][3], char player) {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}


//Person 4: Ask a Trivia Question -------------------------------------------------------------
int askTriviaQuestion(char player) {
    static int used_questions[MAX_QUESTIONS] = {0};
    int question_num;
    char answer;
    
    // Find an unused question
    do {
        question_num = rand() % MAX_QUESTIONS;
    } while (used_questions[question_num]);
    
    used_questions[question_num] = 1;
    
    printf("\nPlayer %c's Question:\n", player);
    printf("%s\n", questions[question_num].question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", questions[question_num].options[i]);
    }
    
    printf("Your answer (A/B/C/D): ");
    scanf(" %c", &answer);
    getchar(); // Clear input buffer
    
    if (answer == questions[question_num].correct_answer) {
        printf("Correct answer!\n");
        return 1;
    } else {
        printf("Wrong answer! The correct answer was %c\n", 
               questions[question_num].correct_answer);
        return 0;
    }
}

//Person 5: Handle Player Turns ---------------------------------------------------------------
void playTurn(char board[3][3], char player) {
    int row, col;
    int validMove = 0;
    
    if (!askTriviaQuestion(player)) {
        printf("Incorrect answer! Skipping turn...\n");
        return;
    }
    
    while (!validMove) {
        printf("Player %c, enter row (0-2) and column (0-2) for your move: ", player);
        scanf("%d %d", &row, &col);
        getchar(); // Clear input buffer
        
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == ' ') {
            board[row][col] = player;
            validMove = 1;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

//Person 6: Main Function (Game Loop and Execution Flow)--------------------------------------
int main() {
    srand(time(NULL));  // Initialize random seed
    loadQuestions();    // Load questions from file
    
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    
    int turns = 0;
    char currentPlayer = 'X';
    
    printf("Welcome to Trivia Tic-Tac-Toe!\n");
    printf("Answer correctly to place your mark on the board.\n\n");
    
    while (turns < 9) {
        displayBoard(board);
        playTurn(board, currentPlayer);
        
        if (checkWinner(board, currentPlayer)) {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }
        
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        turns++;
    }
    
    if (turns == 9) {
        displayBoard(board);
        printf("It's a draw!\n");
    }
    
    return 0;
}