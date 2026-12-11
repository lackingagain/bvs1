#include <stdio.h>

/* Host version of hello for the Linux diagnosis (Lecture 9, Exercise 8,
   Task 6): an ordinary Linux program, built with the VM's gcc, not for
   the RV64 target. strace shows the system calls behind puts(). */

int main(void)
{
    puts("Hello BVS1");
    return 0;
}
