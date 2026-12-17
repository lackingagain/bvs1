/*
 * Exercise 9: the shell. You write this file; keep it for CP3.
 *
 * The shell is process 1 (main.c creates it). It is part of the OS
 * image, but it talks to the OS only through system calls, the same ones
 * a tape program uses (syscall.h):
 *
 *   process_write(buf, len)      output
 *   process_getc()               next input character, or -1 if none yet
 *   process_spawn(name)          load a program: its process number, or < 0
 *   process_wait(pid, &status)   0: finished (status set); 1: still running
 *   process_list()               the OS lists the programs on the tape
 */

#include "loader.h"
#include "process.h"
#include "shell.h"
#include "syscall.h"
#include "words.h"

#define LINE_SIZE 64
#define MAX_WORDS 4

#define KEY_BACKSPACE 0x08
#define KEY_DELETE    0x7f      /* what most terminals send for Backspace */

/* Provided helpers: output through the write system call. */

void print(const char *s)
{
    unsigned long len = 0;

    while (s[len] != '\0') {
        ++len;
    }
    process_write(s, len);
}

void print_int(int v)
{
    char buf[12];
    int i = sizeof buf;
    unsigned int u = v < 0 ? 0u - (unsigned int)v : (unsigned int)v;

    buf[--i] = '\0';
    do {
        buf[--i] = (char)('0' + u % 10);
        u /= 10;
    } while (u != 0);
    if (v < 0) {
        buf[--i] = '-';
    }
    print(&buf[i]);
}

int equal(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

/*
 * Task 1: read one line into line[] (at most size - 1 characters, then
 * '\0'). Ask for characters with process_getc(); -1 means "nothing typed
 * yet". Echo every accepted character. Enter (\r or \n) ends the line
 * and moves to a new line on the screen. Backspace (KEY_BACKSPACE or
 * KEY_DELETE) removes the last character, on the screen with "\b \b".
 */
static void read_line(char *line, int size)
{
    (void)line;
    (void)size;
    /* TODO: replace these two lines */
    print("shell: read_line() is not written yet\n");
    process_exit(1);
}

/*
 * Task 2: spawn the program `name`. If that fails, print
 *   shell: <name>: <reason>          (reason: loader_error(-result))
 * otherwise wait until it has finished and print
 *   shell: <name> exited <status>
 */
void run(const char *name)
{
    (void)name;
    /* TODO */
}

void shell_main(void)
{
    char line[LINE_SIZE];
    char *words[MAX_WORDS];

    for (;;) {
        print("bvs1> ");
        read_line(line, sizeof line);

        int n = split_words(line, words, MAX_WORDS);

        if (n == 0) {
            continue;
        }

        /* Task 2: help, list, run <name>, anything else: unknown command */
        (void)words;
        print("unknown command\n");
    }
}
