#include <criterion/criterion.h>
#include "builtins.h"
#include <unistd.h>

Test(builtins, cd_changes_directory) {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));

    char *args[] = {"cd", "..", NULL};
    shell_cd(args);

    char new_cwd[1024];
    getcwd(new_cwd, sizeof(new_cwd));

    cr_assert_neq(strcmp(cwd, new_cwd), 0, "cd should change directory");
}

Test(builtins, exit_returns_status) {
    char *args[] = {"exit", NULL};
    int status = shell_exit(args);
    cr_assert_eq(status, 0, "exit should return 0 to stop shell");
}
