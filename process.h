#ifndef BVS1_PROCESS_H
#define BVS1_PROCESS_H

#include <stdint.h>

#include "trap.h"

/*
 * Public process interface from Lecture 5 on.
 *
 * This is the students' Exercise 2 header with three changes:
 *   - struct context context   becomes   struct trap_frame frame;
 *   - process_run() disappears: main() no longer runs processes itself;
 *   - os_run() hands the CPU to the first process and never returns.
 *
 * The field order matters: libkernel.a is compiled against it.
 */

#define STACK_SIZE 4096

typedef void (*process_entry_t)(void);

enum process_state {
    READY,
    RUNNING,
    FINISHED
};

struct process {
    process_entry_t entry;
    uint8_t stack[STACK_SIZE];
    struct trap_frame frame;
    enum process_state state;
    int exit_status;
};

void process_create(struct process *process, process_entry_t entry);
void process_exit(int status);

void os_run(void) __attribute__((noreturn));

#endif
