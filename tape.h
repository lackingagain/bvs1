#ifndef BVS1_TAPE_H
#define BVS1_TAPE_H

/*
 * Provided scaffold: a sequential tape.
 *
 * QEMU places the tape image file in RAM at TAPE_BASE before the CPU
 * starts (-device loader,...,force-raw=on). This driver turns that memory
 * into a device that can only be read from front to back, like a tape: a
 * read position, rewind, read and skip. There is no tape controller: the
 * abstraction is the point, not the hardware.
 */

#define TAPE_BASE 0x84000000UL
#define TAPE_SIZE 0x00100000UL      /* 1 MiB; the image may be shorter */

/* Move the read position back to the start of the tape. */
void tape_rewind(void);

/* Copy the next n bytes to buf and advance. Returns the number of bytes
   copied: fewer than n only at the end of the tape area. */
unsigned long tape_read(void *buf, unsigned long n);

/* Advance by n bytes without copying (fast-forward). Returns the number
   of bytes skipped. */
unsigned long tape_skip(unsigned long n);

#endif
