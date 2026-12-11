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

#endif
