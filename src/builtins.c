#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "builtins.h"

int shell_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "kalmish: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) perror("kalmish");
    }
    return 1;
}

int shell_exit(char **args) {
    return 0;
}

int shell_pwd(char **args) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("kalmish");
    }
    return 1;
}

char *builtin_str[] = { "cd", "exit", "pwd" };
int (*builtin_func[]) (char **) = { &shell_cd, &shell_exit, &shell_pwd };

int shell_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}
