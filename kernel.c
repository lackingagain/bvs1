#include <stddef.h>
#include <stdint.h>

#include "process.h"
#include "riscv.h"
#include "scheduler.h"
#include "syscall.h"
#include "trap.h"
#include "uart.h"

#define MAX_PROCESSES 16
#define TIME_SLICE (TIMER_HZ / 100)

static struct process *table[MAX_PROCESSES];
static unsigned int process_count = 0;
static struct process *current = NULL;
static int finished_announced = 0;
static unsigned long tick_count = 0;

static unsigned char idle_stack[STACK_SIZE];
static struct trap_frame idle_frame;

// Returns the 16-byte-aligned high end of a stack buffer (RISC-V stacks grow
// down).
static uintptr_t align_stack_top(unsigned char *stack, size_t size) {
  return ((uintptr_t)(stack + size)) & ~(uintptr_t)0xFUL;
}

// Returns the 1-based position of process p in the table, or 0 if not found.
static unsigned int process_number(const struct process *p) {
  for (unsigned int i = 0; i < process_count; i++) {
    if (table[i] == p) {
      return i + 1;
    }
  }
  return 0;
}

// Clears all 32 registers and pc in a trap frame so a new process starts clean.
static void zero_frame(struct trap_frame *f) {
  for (int i = 0; i < 32; i++) {
    f->regs[i] = 0;
  }
  f->pc = 0;
}

// First-entry wrapper: runs the process function and calls process_exit(0) if
// it returns
static void process_start(void) {
  current->entry();
  process_exit(0);
}

// Safe fallback loop: sleeps via wfi with interrupts enabled when no process is
// READY.
static void idle_loop(void) {
  for (;;) {
    __asm__ volatile("wfi");
  }
}

// Initializes a process's stack, first trap frame, and READY state, then adds
// it to the table.
void process_create(struct process *process, process_entry_t entry) {
  if (process == NULL || entry == NULL || process_count >= MAX_PROCESSES) {
    return;
  }

  process->entry = entry;
  process->state = READY;
  process->exit_status = 0;

  zero_frame(&process->trap);
  process->trap.regs[REG_SP] = align_stack_top(process->stack, STACK_SIZE);
  process->trap.pc = (uintptr_t)process_start;

  table[process_count++] = process;
}

// Decodes mcause, handles timer/exit/fault, schedules the next process, and
// returns its frame.
struct trap_frame *trap_handler(struct trap_frame *trapped) {
  uintptr_t cause = csr_read(mcause);
  int is_interrupt = (cause & MCAUSE_INTERRUPT) != 0;
  uintptr_t code = MCAUSE_CODE(cause);

  if (current == NULL) {
    if (is_interrupt && code == IRQ_MACHINE_TIMER) {
      timer_arm(TIME_SLICE);
    }
  } else if (is_interrupt && code == IRQ_MACHINE_TIMER) {
    tick_count++;
    // uart_puts("os: tick ");
    // uart_put_dec((int64_t)tick_count);
    // uart_puts(" (p");
    // uart_put_dec((int64_t)process_number(current));
    // uart_puts(")\n");

    timer_arm(TIME_SLICE);
    current->state = READY;
  } else if (!is_interrupt && code == EXC_ECALL_FROM_M &&
             trapped->regs[REG_A7] == SYS_EXIT) {
    current->state = FINISHED;
    current->exit_status = (int)trapped->regs[REG_A0];
    uart_puts("os: process ");
    uart_put_dec((int64_t)process_number(current));
    uart_puts(" exited ");
    uart_put_dec((int64_t)current->exit_status);
    uart_puts("\n");
  } else {
    uart_puts("trap: cause ");
    uart_put_dec((int64_t)code);
    uart_puts(" at ");
    uart_put_hex((uint64_t)trapped->pc);
    uart_puts(" in process ");
    uart_put_dec((int64_t)process_number(current));
    uart_puts("\n");
    current->state = FINISHED;
    current->exit_status = -1;
  }

  struct process *next = schedule(table, process_count, current);
  if (next != NULL) {
    current = next;
    current->state = RUNNING;
    return &current->trap;
  }

  current = NULL;
  if (!finished_announced) {
    finished_announced = 1;
    uart_puts("os: all processes finished\n");
  }
  return &idle_frame;
}

// _start -> main() -> os_run() -> os_start()
// Sets up idle, mtvec, and the timer, then starts the first READY process via
// os_start (never returns).
void os_run(void) {
  zero_frame(&idle_frame);
  idle_frame.regs[REG_SP] = align_stack_top(idle_stack, STACK_SIZE);
  idle_frame.pc = (uintptr_t)idle_loop;

  csr_write(mtvec, trap_entry);
  timer_arm(TIME_SLICE);
  csr_set(mie, MIE_MTIE);

  struct process *first = schedule(table, process_count, NULL);
  if (first != NULL) {
    current = first;
    current->state = RUNNING;
    os_start(&current->trap);
  }

  finished_announced = 1;
  uart_puts("os: all processes finished\n");
  os_start(&idle_frame);
}
