#include <stddef.h>
#include <stdint.h>

#include "process.h"
#include "riscv.h"
#include "scheduler.h"
#include "syscall.h"
#include "trap.h"
#include "uart.h"

void process_create(struct process *process, process_entry_t entry) {
  (void)process;
  (void)entry;
  /* TODO (CP2) */
}

struct trap_frame *trap_handler(struct trap_frame *trapped) {
  /* TODO (CP2) */
  return trapped;
}

void os_run(void) {
  /* TODO (CP2) */
  for (;;) {
  }
}
