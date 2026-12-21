#include <stdio.h>
#include <string.h>

#define TOTAL 5

/* The question and its options are stored as text. */
char questions[TOTAL][150] = {
    "Which symbol ends a C statement?\nA. :\nB. ;\nC. .\nD. ,",
    "Which type stores a whole number?\nA. float\nB. char\nC. int\nD. double",
    "Which loop checks its condition first?\nA. do while\nB. while\nC. both always\nD. none",
    "Which function prints output?\nA. scanf\nB. fopen\nC. printf\nD. fclose",
    "What is the first array index?\nA. 0\nB. 1\nC. -1\nD. 2"
};

/* Answers have the same order as the questions. */
char answers[TOTAL] = {'B', 'C', 'B', 'C', 'A'};

/* Our own functions */
int takeQuiz(void);
void saveResult(char roll[], int score);
void showResult(char roll[]);

int main(void) {
    int choice;
    int score;
    char roll[21];

    while (1) {
        printf("\n===== C QUIZ =====\n");
        printf("1. Take quiz\n");
        printf("2. Check result\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter roll number: ");
            scanf("%s", roll);
            score = takeQuiz();
            if (score == -1) {
                return 0;
            }
            printf("Final score: %d/%d\n", score, TOTAL);
            saveResult(roll, score);
        } else if (choice == 2) {
            printf("Enter roll number: ");
            scanf("%s", roll);
            showResult(roll);
        } else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Choose 1, 2 or 3.\n");
        }
    }
    return 0;
}

/* Ask questions and return the score. */
int takeQuiz(void) {
    int i;
    int score = 0;
    char answer;

    for (i = 0; i < TOTAL; i++) {
        printf("\n----- Question %d -----\n", i + 1);
        printf("%s\n", questions[i]);
        printf("Enter A, B, C or D: ");
        if (scanf(" %c", &answer) != 1) {
            return -1;
        }

        if (answer == answers[i]) {
            printf("Correct!\n");
            score = score + 1;
        } else {
            printf("Wrong. Answer is %c.\n", answers[i]);
        }
    }
    return score;
}

/* Add the roll number and score to the file. */
void saveResult(char roll[], int score) {
    FILE *file = fopen("results.txt", "a");
    if (file == NULL) {
        printf("Could not open file.\n");
        return;
    }
    fprintf(file, "%s | %d/%d\n", roll, score, TOTAL);
    fclose(file);
    printf("Result saved.\n");
}

/* Read the file and show results for this roll number. */

void showResult(char roll[]) {
    FILE *file = fopen("results.txt", "r");
    char savedRoll[21];
    int score;
    int total;
    int found = 0;
    int count;

    if (file == NULL) {
        printf("No results available.\n");
        return;
    }

    count = fscanf(file, "%20s | %d/%d", savedRoll, &score, &total);
    while (count == 3) {
        if (strcmp(roll, savedRoll) == 0) {
            printf("Roll number: %s\n", savedRoll);
            printf("Score: %d/%d\n", score, total);
            found = 1;
        }
        count = fscanf(file, "%20s | %d/%d", savedRoll, &score, &total);
    }
    fclose(file);
    if (found == 0) {
        printf("No result found for that roll number.\n");
    }
}
