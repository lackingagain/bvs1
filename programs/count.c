#include "bvs1.h"

/* A program with all three kinds of data:
     label   in .rodata: on the tape, never written
     status  in .data:   on the tape, initialized, written at run time
     hits    in .bss:    NOT on the tape; the loader must zero it */

static const char label[] = "count:";
static int status = 7;
static unsigned long hits[4];

static void print_dec(unsigned long v)
{
    char buf[21];
    unsigned int i = sizeof buf;

    do {
        buf[--i] = (char)('0' + v % 10);
        v /= 10;
    } while (v != 0);
    buf[--i] = ' ';

    write(&buf[i], sizeof buf - i);
}

int main(void)
{
    for (unsigned long i = 0; i < 400000; ++i) {
        hits[i % 4]++;
    }

    print(label);
    for (unsigned int k = 0; k < 4; ++k) {
        print_dec(hits[k]);
        if (hits[k] != 100000) {
            status = 1;         /* the bss did not start at zero */
        }
    }
    print("\n");

    return status;
}
