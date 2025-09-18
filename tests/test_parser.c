#include <criterion/criterion.h>
#include "shell.h"

Test(parser, simple_split) {
    char *input = "ls -l /home";
    char **args = shell_split_line(input);  // ✅ fixed

    cr_assert_str_eq(args[0], "ls");
    cr_assert_str_eq(args[1], "-l");
    cr_assert_str_eq(args[2], "/home");
    cr_assert_null(args[3]);
}

Test(parser, empty_input) {
    char *input = "";
    char **args = shell_split_line(input);  // ✅ fixed
    cr_assert_null(args[0]);
}
