#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include "shell.h"
#include "operators.h"

#define MAX_INPUT 1024
#define MAX_HISTORY 100

char *history[MAX_HISTORY];
int history_count = 0;
int history_index = 0;

struct termios orig_termios;
char history_path[1024];

// --- Terminal raw mode ---
void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON); // disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disable_raw_mode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

// --- History management ---
void add_history(const char *cmd) {
    if (history_count < MAX_HISTORY) {
        history[history_count++] = strdup(cmd);
    } else {
        free(history[0]);
        memmove(history, history + 1, sizeof(char*) * (MAX_HISTORY-1));
        history[MAX_HISTORY-1] = strdup(cmd);
    }
    history_index = history_count;
}

void load_history() {
    snprintf(history_path, sizeof(history_path), "%s/.kalmish_history", getenv("HOME"));
    FILE *f = fopen(history_path, "r");
    if (!f) return;

    char line[MAX_INPUT];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = 0;
        add_history(line);
    }
    fclose(f);
}

void save_history() {
    FILE *f = fopen(history_path, "w");
    if (!f) return;

    for (int i = 0; i < history_count; i++) {
        fprintf(f, "%s\n", history[i]);
    }
    fclose(f);
}

// --- Read line with arrow keys and history ---
char *shell_read_line(void) {
    static char buffer[MAX_INPUT];
    int pos = 0;
    char c;

    enable_raw_mode();
    while (1) {
        if (read(STDIN_FILENO, &c, 1) <= 0) break;

        if (c == '\n') {
            buffer[pos] = '\0';
            write(STDOUT_FILENO, "\n", 1);
            disable_raw_mode();
            return strdup(buffer);
        } else if (c == 127) { // Backspace
            if (pos > 0) {
                pos--;
                write(STDOUT_FILENO, "\b \b", 3);
            }
        } else if (c == 3) { // Ctrl+C
            buffer[0] = '\0';
            pos = 0;
            write(STDOUT_FILENO, "\n", 1);
            printf("kalmish$ ");
        } else if (c == 4) { // Ctrl+D
            disable_raw_mode();
            save_history();
            exit(EXIT_SUCCESS);
        }
        else if (c == 27) { // Escape sequences
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) == 0) continue;
        if (read(STDIN_FILENO, &seq[1], 1) == 0) continue;

        if (seq[0] == '[') {
            if (seq[1] == 'A') { // Up
                if (history_index > 0) {
                    history_index--;
                    while (pos > 0) { write(STDOUT_FILENO, "\b \b", 3); pos--; }
                    strcpy(buffer, history[history_index]);
                    pos = strlen(buffer);
                    write(STDOUT_FILENO, buffer, pos);
                }
            } else if (seq[1] == 'B') { // Down
                if (history_index < history_count - 1) {
                    history_index++;
                    while (pos > 0) { write(STDOUT_FILENO, "\b \b", 3); pos--; }
                    strcpy(buffer, history[history_index]);
                    pos = strlen(buffer);
                    write(STDOUT_FILENO, buffer, pos);
                } else {
                    while (pos > 0) { write(STDOUT_FILENO, "\b \b", 3); pos--; }
                    buffer[0] = '\0';
                    history_index = history_count;
                }
            } else if (seq[1] == 'C') { // Right arrow
                if (pos < strlen(buffer)) {
                    write(STDOUT_FILENO, &buffer[pos], 1);
                    pos++;
                }
            } else if (seq[1] == 'D') { // Left arrow
                if (pos > 0) {
                    write(STDOUT_FILENO, "\b", 1);
                    pos--;
                }
            }
        }
    }
 else if (pos < MAX_INPUT - 1) { // Regular character
            buffer[pos++] = c;
            write(STDOUT_FILENO, &c, 1);
        }
    }

    disable_raw_mode();
    buffer[pos] = '\0';
    return strdup(buffer);
}

// --- Split line into tokens ---
char **shell_split_line(char *line) {
    int bufsize = 64, position = 0;
    char **tokens = malloc(bufsize * sizeof(char *));
    char *token;

    if (!tokens) { fprintf(stderr, "kalmish: allocation error\n"); exit(EXIT_FAILURE); }

    token = strtok(line, " \t\r\n\a");
    while (token) {
        tokens[position++] = token;
        if (position >= bufsize) {
            bufsize += 64;
            tokens = realloc(tokens, bufsize * sizeof(char *));
            if (!tokens) { fprintf(stderr, "kalmish: allocation error\n"); exit(EXIT_FAILURE); }
        }
        token = strtok(NULL, " \t\r\n\a");
    }
    tokens[position] = NULL;
    return tokens;
}

// --- Shell loop ---
void shell_loop() {
    char *line;
    int status;

    load_history(); // Load persistent history

    do {
        printf("kalmish$ ");
        fflush(stdout);
        line = shell_read_line();
        if (strlen(line) > 0) {
            add_history(line);
            status = handle_operators(line);
        } else {
            status = 1;
        }
        free(line);
    } while (status);

    save_history();
}
