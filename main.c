/*
 * CP3 target: the OS start-up creates the shell as process 1.
 *
 * Everything else happens at the user's request: the shell spawns
 * programs from the tape and waits for them.
 */

#include "process.h"
#include "shell.h"

static struct process shell;

int main(void)
{
    process_create(&shell, shell_main);
    os_run();
}
