#include <criterion/criterion.h>
#include "operators.h"
#include "shell.h"
#include "builtins.h"

// Test running simple commands through handle_operators

Test(executor, run_ls) {
    char line[] = "ls";
    int status = handle_operators(line);
    cr_assert_eq(status, 1, "run 'ls' should return 1 (keep shell alive)");
}

Test(executor, invalid_command) {
    char line[] = "nonexistent_command";
    int status = handle_operators(line);
    cr_assert_eq(status, 1, "invalid command should return 1 (shell stays alive)");
}

Test(executor, run_pipeline) {
    char line[] = "ls | wc";
    int status = handle_operators(line);
    cr_assert_eq(status, 0, "pipeline should return 0 on success");
}

Test(executor, run_and_operator) {
    char line[] = "true && echo success";
    int status = handle_operators(line);
    cr_assert_eq(status, 1, "AND operator should return 1 if second command runs");
}

Test(executor, run_or_operator) {
    char line[] = "false || echo success";
    int status = handle_operators(line);
    cr_assert_eq(status, 1, "OR operator should return 1 if second command runs");
}
