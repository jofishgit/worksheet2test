#include "source/shell.h"
#include "drivers/keyboard.h"
#include "drivers/fb.h"

struct command {
    const char *name;
    const char *description;
    void (*fn)(char *args);
};

static int str_eq(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

static char *skip_spaces(char *s) {
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    return s;
}

static void cmd_help(char *args);
static void cmd_echo(char *args);
static void cmd_clear(char *args);
static void cmd_version(char *args);
static void cmd_shutdown(char *args);

static const struct command commands[] = {
    { "help",     "Show available commands",        cmd_help },
    { "echo",     "Display text: echo <message>",   cmd_echo },
    { "clear",    "Clear the framebuffer screen",   cmd_clear },
    { "version",  "Display OS version",             cmd_version },
    { "shutdown", "Halt the system safely",         cmd_shutdown }
};

#define NUM_COMMANDS (sizeof(commands) / sizeof(commands[0]))

static void cmd_help(char *args) {
    (void)args;
    fb_write_string("Available commands:\n");
    for (unsigned int i = 0; i < NUM_COMMANDS; i++) {
        fb_write_string("  ");
        fb_write_string(commands[i].name);
        fb_write_string(" - ");
        fb_write_string(commands[i].description);
        fb_put_char('\n');
    }
}

static void cmd_echo(char *args) {
    if (args != 0 && *args != '\0') {
        fb_write_string(args);
    }
    fb_put_char('\n');
}

static void cmd_clear(char *args) {
    (void)args;
    fb_clear();
}

static void cmd_version(char *args) {
    (void)args;
    fb_write_string("MyOS v0.2 (Worksheet 2 Part 2 - IRQ1 & Shell)\n");
}

static void cmd_shutdown(char *args) {
    (void)args;
    fb_write_string("Shutting down... system halted.\n");
    asm volatile("cli");
    for (;;) {
        asm volatile("hlt");
    }
}

static void execute_line(char *line) {
    char *cmd = skip_spaces(line);
    if (*cmd == '\0') {
        return; /* Empty input */
    }

    char *args = cmd;
    while (*args != '\0' && *args != ' ' && *args != '\t') {
        args++;
    }

    if (*args != '\0') {
        *args = '\0';
        args = skip_spaces(args + 1);
    }

    for (unsigned int i = 0; i < NUM_COMMANDS; i++) {
        if (str_eq(cmd, commands[i].name)) {
            commands[i].fn(args);
            return;
        }
    }

    fb_write_string("Unknown command: ");
    fb_write_string(cmd);
    fb_write_string(" (type 'help')\n");
}

void shell_run(void) {
    char line[SHELL_MAX_LINE];

    fb_write_string("Type 'help' for a list of commands.\n\n");

    for (;;) {
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_write_string("myos> ");
        fb_set_color(FB_WHITE, FB_BLACK);

        readline(line, SHELL_MAX_LINE);
        execute_line(line);
    }
}
