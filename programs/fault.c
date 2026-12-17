/* A tape program that ends with an illegal instruction: the OS reports
   the trap, ends the process, and the shell goes on. */

#include "bvs1.h"

int main(void)
{
    print("fault: about to execute an illegal instruction\n");
    __asm__ volatile (".word 0");
    print("fault: not reached\n");
    return 0;
}
