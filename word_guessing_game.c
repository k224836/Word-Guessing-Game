#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define QUESTIONS_PER_GAME 5
#define MAX_WRONG_ANSWERS 3
#define MAX_PLAYERS 20
#define NAME_LENGTH 64
#define INPUT_LENGTH 256

typedef struct {
    const char *answer;
    const char *hint;
} Word;

typedef struct {
    char name[NAME_LENGTH];
    int score;
} Player;

static const Word EASY_WORDS[] = {
    {"pet", "A tamed animal."},
    {"wood", "A material used to make paper and furniture."},
    {"paper", "A material commonly used for writing."},
    {"map", "A diagrammatic representation of an area."},
    {"book", "It contains written or printed information."},
    {"key", "It is used to open a lock."},
    {"spoon", "A utensil commonly used for eating."},
    {"plate", "A dish on which food is served."},
    {"sofa", "A piece of furniture used for sitting."},
    {"bread", "A common type of food made from flour."},
    {"bed", "A person sleeps on it."},
    {"disk", "A medium that can be used for computer storage."},
    {"cone", "A shape associated with a classic ice-cream wafer."},
    {"cold", "A condition often experienced in winter."},
    {"joy", "A feeling of great happiness."},
    {"happy", "A feeling of pleasure or contentment."},
    {"table", "A piece of furniture often used as a work surface."},
    {"dial", "A number can be entered on a telephone by using it."},
    {"bomb", "An explosive device."},
    {"ball", "A familiar item used in many sports and games."}
};

static const Word HARD_WORDS[] = {
    {"communication", ""},
    {"myriad", ""},
    {"plethora", ""},
    {"amplify", ""},
    {"phenomenon", ""},
    {"scissor", ""},
    {"entrepreneur", ""},
    {"pathology", ""},
    {"neuroscience", ""},
    {"bizarre", ""},
    {"trigger", ""},
    {"inept", ""},
    {"physiology", ""},
    {"psychology", ""},
    {"phenomenal", ""},
    {"undisputed", ""},
    {"incarnate", ""},
    {"dispensary", ""},
    {"diaphragm", ""},
    {"rhythm", ""}
};

#define WORD_COUNT (sizeof(EASY_WORDS) / sizeof(EASY_WORDS[0]))

static int read_line(const char *prompt, char *buffer, size_t size) {
    size_t length;
    int ch;

    if (prompt != NULL) {
        fputs(prompt, stdout);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the remainder of an overlong input line. */
        }
    }

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
    return 1;
}

static void trim(char *text) {
    size_t start = 0;
    size_t end = strlen(text);

    while (text[start] != '\0' && isspace((unsigned char)text[start])) {
        ++start;
    }
    while (end > start && isspace((unsigned char)text[end - 1])) {
        --end;
    }
    if (start > 0) {
        memmove(text, text + start, end - start);
    }
    text[end - start] = '\0';
}

static void normalize_answer(char *text) {
    size_t i;
    trim(text);
    for (i = 0; text[i] != '\0'; ++i) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

static int read_integer(const char *prompt, int minimum, int maximum, int *value) {
    char line[INPUT_LENGTH];
    char *end_pointer;
    long parsed;

    for (;;) {
        if (!read_line(prompt, line, sizeof(line))) {
            return 0;
        }
        trim(line);
        errno = 0;
        parsed = strtol(line, &end_pointer, 10);
        if (line[0] != '\0' && *end_pointer == '\0' && errno != ERANGE &&
            parsed >= minimum && parsed <= maximum) {
            *value = (int)parsed;
            return 1;
        }
        printf("Please enter a number from %d to %d.\n", minimum, maximum);
    }
}

static int read_level(void) {
    char line[INPUT_LENGTH];

    for (;;) {
        if (!read_line("Choose difficulty: [E]asy or [D]ifficult: ", line, sizeof(line))) {
            return -1;
        }
        trim(line);
        if (line[0] != '\0' && line[1] == '\0') {
            int choice = tolower((unsigned char)line[0]);
            if (choice == 'e') {
                return 0;
            }
            if (choice == 'd') {
                return 1;
            }
        }
        puts("Please enter E for Easy or D for Difficult.");
    }
}

static void shuffle_indices(size_t indices[WORD_COUNT]) {
    size_t i;
    for (i = 0; i < WORD_COUNT; ++i) {
        indices[i] = i;
    }
    for (i = WORD_COUNT - 1; i > 0; --i) {
        size_t j = (size_t)rand() % (i + 1);
        size_t temporary = indices[i];
        indices[i] = indices[j];
        indices[j] = temporary;
    }
}

static void make_mask(const char *answer, char *masked, size_t capacity) {
    size_t i;
    size_t length = strlen(answer);

    if (capacity == 0) {
        return;
    }
    if (length + 1 > capacity) {
        masked[0] = '\0';
        return;
    }

    for (i = 0; i < length; ++i) {
        if (i == 0 || i == length - 1 || i % 2 == 0) {
            masked[i] = answer[i];
        } else {
            masked[i] = '_';
        }
    }
    masked[length] = '\0';
}

static int play_round(const char *player_name, int difficult) {
    const Word *word_list = difficult ? HARD_WORDS : EASY_WORDS;
    size_t order[WORD_COUNT];
    int score = 0;
    int wrong_answers = 0;
    int question;

    shuffle_indices(order);
    printf("\n========================================\n");
    printf("Player: %s\n", player_name);
    printf("Difficulty: %s\n", difficult ? "Difficult" : "Easy");
    printf("You will receive up to %d questions. Three incorrect answers end the game.\n",
           QUESTIONS_PER_GAME);

    for (question = 0; question < QUESTIONS_PER_GAME && wrong_answers < MAX_WRONG_ANSWERS; ++question) {
        const Word *current = &word_list[order[question]];
        char masked[INPUT_LENGTH];
        char answer[INPUT_LENGTH];

        make_mask(current->answer, masked, sizeof(masked));
        printf("\nQuestion %d of %d\n", question + 1, QUESTIONS_PER_GAME);
        if (!difficult && current->hint[0] != '\0') {
            printf("Hint: %s\n", current->hint);
        }
        printf("Word: %s\n", masked);

        if (!read_line("Your guess: ", answer, sizeof(answer))) {
            puts("Input ended. Finishing this round.");
            break;
        }
        normalize_answer(answer);

        if (strcmp(answer, current->answer) == 0) {
            puts("Correct! +1 point.");
            ++score;
        } else {
            printf("Incorrect. The correct word was '%s'. -1 point.\n", current->answer);
            --score;
            ++wrong_answers;
            if (wrong_answers == MAX_WRONG_ANSWERS) {
                puts("Game over: you have used all three incorrect answers.");
            }
        }
        printf("Current score: %d\n", score);
    }

    printf("\n%s's final score: %d\n", player_name, score);
    return score;
}

static void save_individual_result(const Player *player, int difficult) {
    FILE *file = fopen("Individual.txt", "a");
    if (file == NULL) {
        perror("Could not open Individual.txt");
        return;
    }
    fprintf(file, "Player: %s | Difficulty: %s | Score: %d\n",
            player->name, difficult ? "Difficult" : "Easy", player->score);
    fclose(file);
    puts("Result saved to Individual.txt.");
}

static void save_tournament_results(const Player players[], int count, int difficult) {
    FILE *file = fopen("Tournament.txt", "a");
    int i;
    if (file == NULL) {
        perror("Could not open Tournament.txt");
        return;
    }
    fprintf(file, "\nTournament (%d players, %s)\n", count,
            difficult ? "Difficult" : "Easy");
    for (i = 0; i < count; ++i) {
        fprintf(file, "%d. %s | Score: %d\n", i + 1, players[i].name, players[i].score);
    }
    fclose(file);
    puts("Tournament results saved to Tournament.txt.");
}

static int play_individual(void) {
    Player player = {{0}, 0};
    int difficult;

    if (!read_line("Enter your name: ", player.name, sizeof(player.name))) {
        return 0;
    }
    trim(player.name);
    if (player.name[0] == '\0') {
        puts("Name cannot be empty.");
        return 1;
    }

    difficult = read_level();
    if (difficult < 0) {
        return 0;
    }
    player.score = play_round(player.name, difficult);
    save_individual_result(&player, difficult);
    return 1;
}

static int play_tournament(void) {
    Player players[MAX_PLAYERS] = {{{0}, 0}};
    int count;
    int difficult;
    int i;
    int highest_score = INT_MIN;

    if (!read_integer("Number of players (2-20): ", 2, MAX_PLAYERS, &count)) {
        return 0;
    }
    difficult = read_level();
    if (difficult < 0) {
        return 0;
    }

    for (i = 0; i < count; ++i) {
        char prompt[80];
        (void)snprintf(prompt, sizeof(prompt), "Enter name for player %d: ", i + 1);
        if (!read_line(prompt, players[i].name, sizeof(players[i].name))) {
            puts("Input ended. Tournament cancelled.");
            return 0;
        }
        trim(players[i].name);
        if (players[i].name[0] == '\0') {
            (void)snprintf(players[i].name, sizeof(players[i].name), "Player %d", i + 1);
        }
        players[i].score = play_round(players[i].name, difficult);
        if (players[i].score > highest_score) {
            highest_score = players[i].score;
        }
    }

    puts("\n========== TOURNAMENT RESULTS ==========");
    for (i = 0; i < count; ++i) {
        printf("%-24s %d\n", players[i].name, players[i].score);
    }
    printf("Winner(s): ");
    for (i = 0; i < count; ++i) {
        if (players[i].score == highest_score) {
            printf("%s ", players[i].name);
        }
    }
    printf("with %d point%s.\n", highest_score, highest_score == 1 ? "" : "s");
    save_tournament_results(players, count, difficult);
    return 1;
}

static void show_help(void) {
    puts("\nWORD GUESSING GAME — HOW TO PLAY");
    puts("Guess the complete word from the partially hidden word shown on screen.");
    puts("Easy mode provides a definition as a hint; Difficult mode provides no hint.");
    puts("A correct answer adds one point. An incorrect answer removes one point.");
    puts("The round contains up to five questions and ends after three incorrect answers.");
    puts("Choose Individual mode to play alone or Tournament mode to compare scores with friends.");
    puts("Individual and tournament results are appended to text files in the game folder.\n");
}

int main(void) {
    char choice[INPUT_LENGTH];
    srand((unsigned int)time(NULL));

    puts("========================================");
    puts("          WORD GUESSING GAME");
    puts("========================================");

    for (;;) {
        puts("\n1. Individual game");
        puts("2. Tournament with friends");
        puts("3. Help");
        puts("0. Exit");
        if (!read_line("Select an option: ", choice, sizeof(choice))) {
            break;
        }
        trim(choice);

        if (strcmp(choice, "1") == 0) {
            if (!play_individual()) {
                break;
            }
        } else if (strcmp(choice, "2") == 0) {
            if (!play_tournament()) {
                break;
            }
        } else if (strcmp(choice, "3") == 0) {
            show_help();
        } else if (strcmp(choice, "0") == 0) {
            puts("Thanks for playing!");
            break;
        } else {
            puts("Invalid option. Choose 0, 1, 2, or 3.");
        }
    }

    return 0;
}
