#include <stdint.h>

#include "tape.h"

/* Provided scaffold: the tape driver. */

static unsigned long position;

void tape_rewind(void)
{
    position = 0;
}

static unsigned long remaining(unsigned long n)
{
    unsigned long left = TAPE_SIZE - position;

    return n < left ? n : left;
}

unsigned long tape_read(void *buf, unsigned long n)
{
    const volatile uint8_t *tape = (const volatile uint8_t *)TAPE_BASE;
    uint8_t *dst = buf;

    n = remaining(n);
    for (unsigned long i = 0; i < n; ++i) {
        dst[i] = tape[position + i];
    }

    position += n;
    return n;
}

unsigned long tape_skip(unsigned long n)
{
    n = remaining(n);
    position += n;
    return n;
}
