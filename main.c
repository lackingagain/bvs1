/*
 * Exercise 8 target: the OS start-up loads one program from the tape.
 *
 * main() is still the OS's start-up. Instead of process_create() with a
 * function of the kernel, it asks the loader for a program by name. The
 * loaded program then runs as an ordinary process under the CP2 OS.
 *
 * PROGRAM selects the program (default "hello"). DIRTY_REGION=1 fills the
 * load region with 0xa5 before loading, as if an earlier program had used
 * it: the situation of a shell that loads one program after another.
 */

#include <stdint.h>

#include "image.h"
#include "loader.h"
#include "process.h"
#include "uart.h"

#ifndef PROGRAM
#define PROGRAM "hello"
#endif

#ifndef DIRTY_REGION
#define DIRTY_REGION 0
#endif

static struct process program;

int main(void)
{
    if (DIRTY_REGION) {
        volatile uint8_t *region = (volatile uint8_t *)LOAD_REGION_START;

        for (unsigned long i = 0; i < LOAD_REGION_SIZE; ++i) {
            region[i] = 0xa5;
        }
    }

    loader_list();

    int result = loader_load(PROGRAM, &program);
    if (result != LOAD_OK) {
        uart_puts("os: cannot load " PROGRAM ": ");
        uart_puts(loader_error(result));
        uart_puts("\n");
    }

    os_run();
}
