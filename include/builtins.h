#ifndef BUILTINS_H
#define BUILTINS_H

int shell_cd(char **args);
int shell_exit(char **args);
int shell_pwd(char **args);
int shell_num_builtins();

extern char *builtin_str[];
extern int (*builtin_func[]) (char **);

#endif
