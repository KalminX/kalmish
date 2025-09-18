# Kalmish – A Simple Interactive Shell in C

**Kalmish** is a lightweight, terminal-based shell written in C, designed to demonstrate core shell concepts including raw input handling, line editing, and command history. It’s a learning project aimed at exploring how real shells work under the hood.

---

## Features

* **Raw Mode Input** – Reads user input **character by character** for immediate response.
* **Backspace Support** – Delete characters interactively using the Backspace key.
* **Command History Navigation** – Scroll through previous commands using the **Up** and **Down** arrow keys.
* **Manual Echoing** – Characters typed are displayed in the terminal manually to support raw mode.
* **Line Editing** – Clears the current line when navigating history or deleting characters.
* **Return Input as String** – Processes the user input and returns it as a dynamically allocated string ready for execution.

---

## How It Works

1. **Enable Raw Mode**

   * Disables standard input buffering and echoing.
   * Lets the shell detect keys like arrows and backspace instantly.

2. **Reading Input**

   * Uses `read()` to capture input **one character at a time**.
   * Stores characters in a buffer while updating a logical cursor position.

3. **Backspace Handling**

   * Detects `127` (DEL) and erases characters both from the buffer and the terminal using `\b \b`.

4. **Arrow Keys / History**

   * Detects escape sequences (`ESC [ A/B`) for Up/Down arrows.
   * Loads previous or next commands from a history array.
   * Clears the current line and redraws the historical command.

5. **Submitting Commands**

   * Pressing Enter (`\n`) finalizes the input and returns a copy of the buffer.

---

## Example Usage

```c
#include "shell.h"

int main() {
    while (1) {
        printf("kalmish> ");
        char *cmd = shell_read_line();
        if (cmd == NULL || strcmp(cmd, "exit") == 0) {
            free(cmd);
            break;
        }

        printf("You typed: %s\n", cmd);
        free(cmd);
    }
    return 0;
}
```

**Output:**

```
kalmish> ls
You typed: ls
kalmish> echo hello
You typed: echo hello
kalmish> [Press Up Arrow]
You typed: echo hello
```

---

## Notes

* Currently supports **Up/Down history**, **backspace**, and raw input echoing.
* Left/Right arrow navigation and command execution are not yet implemented.
* Designed as a learning tool for understanding how real shells handle input, line editing, and character-level control.

---

## Compilation

```bash
gcc -o kalmish main.c shell.c
./kalmish
```

---

## License

MIT License – free to use, modify, and learn from.
