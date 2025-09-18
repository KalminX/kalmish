#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "operators.h"
#include "shell.h"
#include "builtins.h"

// Run single command
int run_command(char **args) {
    if (args[0] == NULL) return 1;

    for (int i = 0; i < shell_num_builtins(); i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }

    pid_t pid = fork();
    int status;

    if (pid == 0) {
        if (execvp(args[0], args) == -1) perror("kalmish");
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("kalmish");
    } else {
        waitpid(pid, &status, 0);
    }

    return 1;   // Always keep shell alive after running external commands
}

// Handle cmd1 | cmd2
int run_pipeline(char *cmd1, char *cmd2) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t p1 = fork();
    if (p1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]); close(fd[1]);
        char **args1 = shell_split_line(cmd1);
        execvp(args1[0], args1);
        perror("kalmish");
        exit(EXIT_FAILURE);
    }

    pid_t p2 = fork();
    if (p2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]); close(fd[1]);
        char **args2 = shell_split_line(cmd2);
        execvp(args2[0], args2);
        perror("kalmish");
        exit(EXIT_FAILURE);
    }

    close(fd[0]); close(fd[1]);
    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);

    return 1;
}

int handle_operators(char *line) {
    // Pipeline first (| but not ||)
    char *pipe_pos = strstr(line, "|");
    if (pipe_pos && !(strstr(line, "||"))) {
        *pipe_pos = '\0';
        char *cmd1 = line;
        char *cmd2 = pipe_pos + 1;
        return run_pipeline(cmd1, cmd2);
    }

    // AND (&&)
    char *and_pos = strstr(line, "&&");
    if (and_pos) {
        *and_pos = '\0';
        char *cmd1 = line;
        char *cmd2 = and_pos + 2;

        char **args1 = shell_split_line(cmd1);
        int status = run_command(args1);
        free(args1);

        if (status == 0) {
            char **args2 = shell_split_line(cmd2);
            status = run_command(args2);
            free(args2);
        }
        return status;
    }

    // OR (||)
    char *or_pos = strstr(line, "||");
    if (or_pos) {
        *or_pos = '\0';
        char *cmd1 = line;
        char *cmd2 = or_pos + 2;

        char **args1 = shell_split_line(cmd1);
        int status = run_command(args1);
        free(args1);

        if (status != 0) {
            char **args2 = shell_split_line(cmd2);
            status = run_command(args2);
            free(args2);
        }
        return status;
    }

    // Normal command
    char **args = shell_split_line(line);
    int status = run_command(args);
    free(args);
    return status;
}
