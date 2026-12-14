#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
static double get_time_seconds(void) {
    return GetTickCount64() / 1000.0;
}
#else
#include <sys/time.h>
static double get_time_seconds(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000.0;
}
#endif

#define MAX_SENTENCES 100
#define MAX_TEXT 500
#define MAX_NAME 80
#define HISTORY_FILE "history.txt"
#define BEST_FILE "best.txt"

static void remove_newline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

static void safe_filename_name(const char *source, char *dest, size_t size) {
    size_t j = 0;
    for (size_t i = 0; source[i] && j + 1 < size; i++) {
        char c = source[i];
        if (c == ' ' || c == '\t') c = '_';
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_' || c == '-') {
            dest[j++] = c;
        }
    }
    dest[j] = '\0';
}

static int load_sentences(char sentences[][MAX_TEXT]) {
    FILE *fp = fopen("sentences.txt", "r");
    int count = 0;

    if (!fp) return -1;

    while (count < MAX_SENTENCES &&
           fgets(sentences[count], MAX_TEXT, fp)) {
        remove_newline(sentences[count]);
        if (sentences[count][0] != '\0') count++;
    }

    fclose(fp);
    return count;
}

static int read_best_score(const char *student_key) {
    FILE *fp = fopen(BEST_FILE, "r");
    char stored_name[MAX_NAME];
    int score, best = 0;

    if (!fp) return 0;

    while (fscanf(fp, "%79s %d", stored_name, &score) == 2) {
        if (strcmp(stored_name, student_key) == 0) {
            best = score;
            break;
        }
    }

    fclose(fp);
    return best;
}

static void save_best_score(const char *student_key, int new_best) {
    char names[200][MAX_NAME];
    int scores[200], count = 0, found = 0;
    FILE *fp = fopen(BEST_FILE, "r");

    if (fp) {
        while (count < 200 &&
               fscanf(fp, "%79s %d", names[count], &scores[count]) == 2) {
            if (strcmp(names[count], student_key) == 0) {
                if (new_best > scores[count]) scores[count] = new_best;
                found = 1;
            }
            count++;
        }
        fclose(fp);
    }

    if (!found && count < 200) {
        snprintf(names[count], MAX_NAME, "%s", student_key);
        scores[count] = new_best;
        count++;
    }

    fp = fopen(BEST_FILE, "w");
    if (!fp) {
        printf("Warning: could not update best-score file.\n");
        return;
    }

    for (int i = 0; i < count; i++)
        fprintf(fp, "%s %d\n", names[i], scores[i]);

    fclose(fp);
}

static void show_last_ten(void) {
    char lines[10][MAX_TEXT + 180];
    int count = 0;
    char line[MAX_TEXT + 180];
    FILE *fp = fopen(HISTORY_FILE, "r");

    printf("\n--------------- LAST 10 ATTEMPTS ---------------\n");
    printf("%-18s %-9s %-12s %-10s\n",
           "Student", "WPM", "Accuracy", "Time(s)");

    if (!fp) {
        printf("No attempts recorded yet.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (count < 10) {
            snprintf(lines[count++], sizeof(lines[0]), "%s", line);
        } else {
            for (int i = 0; i < 9; i++)
                snprintf(lines[i], sizeof(lines[i]), "%s", lines[i + 1]);
            snprintf(lines[9], sizeof(lines[9]), "%s", line);
        }
    }
    fclose(fp);

    for (int i = 0; i < count; i++)
        printf("%s", lines[i]);

    printf("------------------------------------------------\n");
}

int main(void) {
    char sentences[MAX_SENTENCES][MAX_TEXT];
    char student[MAX_NAME], student_key[MAX_NAME], typed[MAX_TEXT];
    int sentence_count, target_length, typed_length, correct = 0;
    int best, current_wpm;
    double start, finish, elapsed, wpm, accuracy;
    FILE *fp;

    srand((unsigned int)time(NULL));

    printf("\n============================================\n");
    printf("       TYPESPRINT - TYPING SPEED TEST\n");
    printf("============================================\n");

    printf("Enter student name: ");
    if (!fgets(student, sizeof(student), stdin)) return 1;
    remove_newline(student);

    if (student[0] == '\0') {
        printf("Student name cannot be empty.\n");
        return 1;
    }

    safe_filename_name(student, student_key, sizeof(student_key));
    if (student_key[0] == '\0') {
        printf("Please use a name containing letters or numbers.\n");
        return 1;
    }

    sentence_count = load_sentences(sentences);
    if (sentence_count < 0) {
        printf("Could not open sentences.txt. Keep it beside main.c/program.\n");
        return 1;
    }
    if (sentence_count == 0) {
        printf("sentences.txt is empty. Add at least one sentence.\n");
        return 1;
    }

    const char *target = sentences[rand() % sentence_count];
    target_length = (int)strlen(target);

    printf("\nYour sentence:\n\n%s\n\n", target);
    printf("Press ENTER when you are ready to start...");
    getchar();

    printf("\nStart typing below, then press ENTER:\n");
    start = get_time_seconds();

    if (!fgets(typed, sizeof(typed), stdin)) return 1;
    finish = get_time_seconds();
    remove_newline(typed);

    elapsed = finish - start;
    if (elapsed < 0.01) elapsed = 0.01;

    typed_length = (int)strlen(typed);
    for (int i = 0; i < target_length; i++) {
        if (i < typed_length && typed[i] == target[i]) correct++;
    }

    accuracy = target_length > 0
        ? (100.0 * correct / target_length) : 0.0;
    wpm = (typed_length / 5.0) / (elapsed / 60.0);
    current_wpm = (int)(wpm + 0.5);

    printf("\nYour typing (incorrect characters in red):\n");
    for (int i = 0; i < typed_length; i++) {
        if (i >= target_length || typed[i] != target[i])
            printf("\033[1;31m%c\033[0m", typed[i]);
        else
            putchar(typed[i]);
    }
    printf("\n");

    best = read_best_score(student_key);
    if (current_wpm > best) best = current_wpm;
    save_best_score(student_key, best);

    printf("\n================ RESULTS ================\n");
    printf("Student       : %s\n", student);
    printf("Time taken    : %.2f seconds\n", elapsed);
    printf("Typing speed  : %.2f WPM\n", wpm);
    printf("Accuracy      : %.2f%%\n", accuracy);
    printf("Personal best : %d WPM\n", best);
    printf("==========================================\n");

    fp = fopen(HISTORY_FILE, "a");
    if (fp) {
        fprintf(fp, "%-18s %-9d %-12.2f %-10.2f\n",
                student_key, current_wpm, accuracy, elapsed);
        fclose(fp);
    } else {
        printf("Warning: could not save attempt history.\n");
    }

    show_last_ten();

    printf("\nThanks for using TypeSprint!\n");
    return 0;
}
