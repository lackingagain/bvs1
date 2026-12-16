#include "process.h"
#include "uart.h"
#include <stdint.h>

#define UART0_BASE 0x10000000UL
#define UART_THR 0
#define UART_LSR 5
#define UART_LSR_THRE 0x20

static void permute(char value[]) {
  char tmp;

  /* swap value[0] and value[1] */
  tmp = value[0];
  value[0] = value[1];
  value[1] = tmp;

  uart_puts("process: before yield: ");
  uart_puts(value);
  uart_puts("\n");
  process_yield();

  /* swap value[2] and value[3] */
  tmp = value[2];
  value[2] = value[3];
  value[3] = tmp;
}

static void worker(void) {
  char value[] = "BVS1";
  /* call permute(value) */
  permute(value);

  /* print the final value */
  uart_puts("process: result: ");
  uart_puts(value);
  uart_puts("\n");

  /* exit */
  uart_puts("Workers has worked his work.\n");
  process_exit(0);
}

void main(void) {
  static struct process p;
  process_create(&p, worker);
  os_run();
}
