#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Function declarations
void clearInput(void);
void showRules(void);
void drawHangman(int wrong, int maxWrong);
const char *pickWord(int category);
int isAlreadyGuessed(const char *used, int usedCount, char ch);
void playGame(int *wins, int *losses, int *score);

int main(void) {
    int choice;
    int wins = 0;
    int losses = 0;
    int score = 0;

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n==================================\n");
        printf("           HANGMAN GAME           \n");
        printf("==================================\n");
        printf("1. Start New Game\n");
        printf("2. Rules & Scoring\n");
        printf("3. Exit\n");
        printf("----------------------------------\n");
        printf("Wins: %d | Losses: %d | Score: %d\n", wins, losses, score);
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter 1, 2, or 3.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                playGame(&wins, &losses, &score);
                break;
            case 2:
                showRules();
                break;
            case 3:
                printf("\nThanks for playing! Final Score: %d (Wins: %d, Losses: %d)\n",
                       score, wins, losses);
                return 0;
            default:
                printf("\nInvalid choice! Please select between 1 and 3.\n");
        }
    }

    return 0;
}

// Clears extra characters left in the input buffer
void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Prints game instructions and scoring details
void showRules(void) {
    printf("\n--- RULES & SCORING ---\n");
    printf("1. Pick a word category and a difficulty level.\n");
    printf("2. Guess one letter at a time to uncover the secret word.\n");
    printf("3. Difficulty levels:\n");
    printf("   - Easy   : 6 tries + first letter revealed (10 base pts)\n");
    printf("   - Medium : 6 tries, all letters hidden    (20 base pts)\n");
    printf("   - Hard   : 4 tries, all letters hidden    (30 base pts)\n");
    printf("4. You also earn +5 bonus points for each remaining try when you win.\n");
}

// Draws the hangman figure based on wrong attempts
void drawHangman(int wrong, int maxWrong) {
    int stage = wrong;

    // Scale 4 attempts in Hard mode onto the 6-stage drawing
    if (maxWrong == 4) {
        if (wrong == 1) {
            stage = 2;
        } else if (wrong == 2) {
            stage = 4;
        } else if (wrong == 3) {
            stage = 5;
        } else if (wrong >= 4) {
            stage = 6;
        }
    }

    printf("\n  +---+\n");
    printf("  |   |\n");
    printf("  %c   |\n", (stage >= 1) ? 'O' : ' ');

    if (stage <= 1) {
        printf("      |\n");
    } else if (stage == 2) {
        printf("  |   |\n");
    } else if (stage == 3) {
        printf(" /|   |\n");
    } else {
        printf(" /|\\  |\n");
    }

    if (stage <= 4) {
        printf("      |\n");
    } else if (stage == 5) {
        printf(" /    |\n");
    } else {
        printf(" / \\  |\n");
    }

    printf("      |\n");
    printf("=========\n");
}

// Selects and returns a random word pointer from the chosen category
const char *pickWord(int category) {
    const char *countries[10] = {
        "brazil", "canada", "france", "germany", "greece",
        "india", "japan", "mexico", "norway", "spain"
    };
    const char *food[10] = {
        "burger", "noodles", "pancake", "popcorn", "samosa",
        "biryani", "cheese", "cookie", "muffin", "waffle"
    };
    const char *space[10] = {
        "planet", "galaxy", "meteor", "saturn", "rocket",
        "cosmos", "nebula", "jupiter", "eclipse", "gravity"
    };
    const char *movies[10] = {
        "avatar", "batman", "frozen", "joker", "matrix",
        "titanic", "shrek", "inception", "spiderman", "gladiator"
    };

    int index = rand() % 10;

    switch (category) {
        case 1: return countries[index];
        case 2: return food[index];
        case 3: return space[index];
        default: return movies[index];
    }
}

// Checks if the player already guessed the letter
int isAlreadyGuessed(const char *used, int usedCount, char ch) {
    for (int i = 0; i < usedCount; i++) {
        if (used[i] == ch) {
            return 1;
        }
    }
    return 0;
}

// Runs one complete round of Hangman
void playGame(int *wins, int *losses, int *score) {
    int category = 0;
    int difficulty = 0;

    while (category < 1 || category > 4) {
        printf("\nSelect Category:\n");
        printf("1. Countries\n");
        printf("2. Food\n");
        printf("3. Space\n");
        printf("4. Movies\n");
        printf("Enter choice (1-4): ");

        if (scanf("%d", &category) != 1) {
            printf("Please enter a valid number.\n");
            clearInput();
            category = 0;
            continue;
        }
        clearInput();

        if (category < 1 || category > 4) {
            printf("Choose between 1 and 4 only.\n");
        }
    }

    while (difficulty < 1 || difficulty > 3) {
        printf("\nSelect Difficulty:\n");
        printf("1. Easy   (6 tries + 1st letter clue)\n");
        printf("2. Medium (6 tries)\n");
        printf("3. Hard   (4 tries)\n");
        printf("Enter choice (1-3): ");

        if (scanf("%d", &difficulty) != 1) {
            printf("Please enter a valid number.\n");
            clearInput();
            difficulty = 0;
            continue;
        }
        clearInput();

        if (difficulty < 1 || difficulty > 3) {
            printf("Choose between 1 and 3 only.\n");
        }
    }

    int maxWrong = (difficulty == 3) ? 4 : 6;
    const char *secretWord = pickWord(category);
    int len = (int)strlen(secretWord);

    char guessedWord[30];
    char usedLetters[30];
    int usedCount = 0;
    int wrong = 0;
    int correctCount = 0;

    for (int i = 0; i < len; i++) {
        guessedWord[i] = '_';
    }
    guessedWord[len] = '\0';

    // Reveal the first letter automatically in Easy mode
    if (difficulty == 1) {
        char clue = secretWord[0];
        usedLetters[usedCount] = clue;
        usedCount++;

        for (int i = 0; i < len; i++) {
            if (secretWord[i] == clue) {
                guessedWord[i] = clue;
                correctCount++;
            }
        }
        printf("\nEasy Mode Clue: The letter '%c' is revealed!\n", clue);
    }

    while (wrong < maxWrong && correctCount < len) {
        drawHangman(wrong, maxWrong);

        printf("\nWord: ");
        for (int i = 0; i < len; i++) {
            printf("%c ", guessedWord[i]);
        }

        printf("\nWrong attempts: %d / %d", wrong, maxWrong);
        printf("\nRemaining tries: %d", maxWrong - wrong);

        printf("\nUsed letters: ");
        if (usedCount == 0) {
            printf("None");
        } else {
            for (int i = 0; i < usedCount; i++) {
                printf("%c ", usedLetters[i]);
            }
        }

        char input[20];
        printf("\n\nEnter a letter: ");
        if (scanf("%19s", input) != 1) {
            clearInput();
            continue;
        }
        clearInput();

        if (strlen(input) != 1) {
            printf("Please enter only one letter at a time.\n");
            continue;
        }

        char ch = (char)tolower((unsigned char)input[0]);

        if (!isalpha((unsigned char)ch)) {
            printf("Invalid input! Enter an alphabet (A-Z).\n");
            continue;
        }

        if (isAlreadyGuessed(usedLetters, usedCount, ch)) {
            printf("You already guessed '%c'. Try another letter.\n", ch);
            continue;
        }

        usedLetters[usedCount] = ch;
        usedCount++;

        int found = 0;
        for (int i = 0; i < len; i++) {
            if (secretWord[i] == ch) {
                guessedWord[i] = ch;
                correctCount++;
                found = 1;
            }
        }

        if (found) {
            printf("Good guess!\n");
        } else {
            wrong++;
            printf("Wrong guess!\n");
        }
    }

    drawHangman(wrong, maxWrong);

    if (correctCount == len) {
        int roundPoints = (difficulty * 10) + ((maxWrong - wrong) * 5);
        (*wins)++;
        (*score) += roundPoints;
        printf("\nYou won! The word was: %s\n", secretWord);
        printf("Points earned this round: +%d | Total Score: %d\n", roundPoints, *score);
    } else {
        (*losses)++;
        printf("\nGame Over! The correct word was: %s\n", secretWord);
    }
}