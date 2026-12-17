#ifndef BVS1_SYSCALL_H
#define BVS1_SYSCALL_H

/*
 * Provided scaffold: system-call numbers.
 *
 * A process requests an OS service by placing the number in a7 and the
 * arguments in a0, a1 and executing ecall. The OS returns a result in a0.
 * Tape programs use the same numbers through programs/bvs1.h.
 */

enum {
    SYS_EXIT  = 0,
                        /* 1: not used from Exercise 6 on */
    SYS_WRITE = 2,      /* CP3: a0 buffer, a1 length; result: bytes written */
    SYS_GETC  = 3,      /* CP3: result: next input character, or -1 */
    SYS_SPAWN = 4,      /* CP3: a0 name; result: process number, or < 0 */
    SYS_WAIT  = 5,      /* CP3: a0 process number, a1 &status; result: 0, 1 or -1 */
    SYS_LIST  = 6,      /* CP3: list the programs on the tape; result: 0 */
};

/* The process side, for processes that are part of the OS image, such as
   the shell. A tape program uses the wrappers of programs/bvs1.h. */
long process_write(const char *buf, unsigned long len);
int process_getc(void);
int process_spawn(const char *name);
void process_list(void);
int process_wait(int pid, int *status);

#endif
