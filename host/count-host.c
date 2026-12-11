#include <stdio.h>

/* Host version of count.c for the cross-system diagnosis (Lecture 9):
   hits is 8000 bytes of bss on every system. */

static int status = 7;
static unsigned long hits[1000];

int main(void)
{
    for (unsigned long i = 0; i < 400000; ++i) {
        hits[i % 1000]++;
    }
    if (hits[999] != 400) {
        status = 1;
    }
    printf("count: %lu\n", hits[0]);
    return status;
}
