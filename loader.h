#ifndef BVS1_LOADER_H
#define BVS1_LOADER_H

#include "process.h"

/*
 * Loader interface (CP3).
 *
 * Exercise 8 provides it as libloader.a; for CP3 students implement it
 * in C against tape.h and image.h.
 */

enum load_result {
    LOAD_OK = 0,
    LOAD_NOT_FOUND,     /* no program of that name before the end mark */
    LOAD_BAD_MAGIC,     /* a header without "BVS1": the tape is damaged */
    LOAD_BAD_ADDRESS,   /* linked for another address than the load region */
    LOAD_TOO_LARGE,     /* file content plus bss exceed the load region */
    LOAD_BAD_ENTRY,     /* entry point outside the file content */
    LOAD_SHORT_TAPE,    /* the tape ended inside the program */
    LOAD_BUSY,          /* spawn: the load region holds a program not yet collected */
    LOAD_TABLE_FULL,    /* spawn: no free slot in the process table */
};

/* Find the program `name` on the tape, check its header, copy it into the
   load region, zero its bss and create a READY process that starts at
   its entry point. Returns LOAD_OK or the reason for refusing. */
int loader_load(const char *name, struct process *process);

/* Print one line per program on the tape: name, file size, bss size. */
void loader_list(void);

/* A short text for a load_result, for messages. */
const char *loader_error(int result);

#endif
