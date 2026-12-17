#ifndef BVS1_PROGRAM_H
#define BVS1_PROGRAM_H

/*
 * Provided scaffold: the program side of the BVS1 system-call interface.
 *
 * A tape program is linked on its own. It does not contain the OS and
 * cannot call any OS function by name: its only way into the OS is ecall.
 * The numbers must match the OS's syscall.h.
 */

enum {
    SYS_EXIT  = 0,
    SYS_WRITE = 2,
    SYS_GETC  = 3,      /* from Lecture 10 on */
    SYS_SPAWN = 4,
    SYS_WAIT  = 5,
    SYS_LIST  = 6,
};

static inline long bvs1_syscall2(long number, long arg0, long arg1)
{
    register long a0 __asm__("a0") = arg0;
    register long a1 __asm__("a1") = arg1;
    register long a7 __asm__("a7") = number;

    __asm__ volatile ("ecall"
                      : "+r"(a0)
                      : "r"(a1), "r"(a7)
                      : "memory");

    return a0;
}

/* Write len bytes of buf to the console. Returns the number written. */
static inline long write(const char *buf, unsigned long len)
{
    return bvs1_syscall2(SYS_WRITE, (long)buf, (long)len);
}

/* End the program with an exit status. Does not return. */
static inline __attribute__((noreturn)) void exit(int status)
{
    bvs1_syscall2(SYS_EXIT, status, 0);
    for (;;) {
    }
}

/* Write a zero-terminated string. */
static inline long print(const char *s)
{
    unsigned long len = 0;

    while (s[len] != '\0') {
        ++len;
    }

    return write(s, len);
}

/* The next input character (0 to 255), or -1 if none has arrived yet.
   Never waits: the OS cannot wait inside its trap handler. */
static inline int getc(void)
{
    return (int)bvs1_syscall2(SYS_GETC, 0, 0);
}

/* The next input character; asks the OS again until there is one. */
static inline int getchar(void)
{
    int c;

    while ((c = getc()) < 0) {
    }

    return c;
}

/* Load the program `name` from the tape as a new process. Returns its
   process number, or a negative number if it cannot be loaded. */
static inline int spawn(const char *name)
{
    return (int)bvs1_syscall2(SYS_SPAWN, (long)name, 0);
}

/* Collect process `pid`: 0 = finished, its exit status is in *status and
   its slot is free again; 1 = still running; -1 = no such process. */
static inline int wait(int pid, int *status)
{
    return (int)bvs1_syscall2(SYS_WAIT, pid, (long)status);
}

/* Let the OS list the programs on the tape. */
static inline void list(void)
{
    (void)bvs1_syscall2(SYS_LIST, 0, 0);
}

#endif
