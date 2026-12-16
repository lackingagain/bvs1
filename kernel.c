/*
 * Checkpoint 2: the OS. You write this file.
 *
 * After main() calls os_run(), the OS runs only inside trap_handler():
 * every entry into the OS is a trap, and the handler returns the frame
 * that the provided return path restores (trap.S, os_start).
 *
 * The Checkpoint 2 sheet, section "Required Semantics", lists what each
 * function must do. You may add static helper functions and data in this
 * file. The bodies below only let the scaffold build; replace them.
 */

#include <stddef.h>
#include <stdint.h>

#include "process.h"
#include "riscv.h"
#include "scheduler.h"
#include "syscall.h"
#include "trap.h"
#include "uart.h"

#define MAX_PROCESSES 8
#define TIME_SLICE (TIMER_HZ / 100)

static struct process *table[MAX_PROCESSES];
static unsigned int count;
static unsigned int finished;
static struct process *current;

static uint8_t idle_stack[256] __attribute__((aligned(16)));
static struct trap_frame idle_frame;

/* First-entry function: a process that returns from entry exits with 0. */
static void process_start(void) {
  current->entry();
  process_exit(0);
}

static void idle(void) {
  for (;;) {
    __asm__ volatile("wfi");
  }
}

/*
 * Prepare a process without running it and enter it in the process
 * table: owned stack, first frame (pc, sp), READY.
 */
void process_create(struct process *process, process_entry_t entry) {
  process->entry = entry;
  process->trap.regs[REG_SP] =
      (uintptr_t)(process->stack + STACK_SIZE) & ~(uintptr_t)15;
  process->trap.pc = (uintptr_t)process_start;
  process->state = READY;

  table[count++] = process;
}

/*
 * The OS: called by trap_entry with the frame of the interrupted process.
 * Handles ecall (exit), the timer interrupt and unexpected traps,
 * then returns the frame to restore.
 */
struct trap_frame *trap_handler(struct trap_frame *trapped) {
  uintptr_t cause = csr_read(mcause);
  unsigned int n = 0;
  struct process *next;

  for (unsigned int i = 0; i < count; i++) {
    if (table[i] == current) {
      n = i + 1;
    }
  }

  if (cause == (MCAUSE_INTERRUPT | IRQ_MACHINE_TIMER)) {
    timer_arm(TIME_SLICE);
    if (current != NULL) {
      current->state = READY;
    }
  } else {
    if (cause == EXC_ECALL_FROM_M &&
        trapped->regs[REG_A7] == (uintptr_t)SYS_EXIT) {
      current->exit_status = (int)trapped->regs[REG_A0];
      uart_puts("os: process ");
      uart_put_dec(n);
      uart_puts(" exited ");
      uart_put_dec(current->exit_status);
      uart_puts("\n");
    } else {
      current->exit_status = -1;
      uart_puts("trap: cause ");
      uart_put_dec((int64_t)cause);
      uart_puts(" at ");
      uart_put_hex(trapped->pc);
      uart_puts(" in process ");
      uart_put_dec(n);
      uart_puts("\n");
    }

    current->state = FINISHED;
    if (++finished == count) {
      uart_puts("os: all processes finished\n");
    }
  }

  next = schedule(table, count, current);
  if (next == NULL) {
    current = NULL;
    return &idle_frame;
  }

  next->state = RUNNING;
  current = next;
  return &next->trap;
}

/*
 * The hand-over from start-up: mtvec, timer, first process, os_start().
 * Never returns.
 */
void os_run(void) {
  idle_frame.regs[REG_SP] = (uintptr_t)(idle_stack + sizeof idle_stack);
  idle_frame.pc = (uintptr_t)idle;

  csr_write(mtvec, trap_entry);
  timer_arm(TIME_SLICE);
  csr_set(mie, MIE_MTIE);

  current = schedule(table, count, NULL);
  current->state = RUNNING;
  os_start(&current->trap);
}
