#ifndef SHELL_H
#define SHELL_H

int handle_operators(char *line);
void shell_loop();
char *shell_read_line(void);
char **shell_split_line(char *line);
void add_history(const char *cmd);

#endif
