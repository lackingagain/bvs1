#include "process.h"
#include "uart.h"
#include <stdint.h>

#define UART0_BASE 0x10000000UL
#define UART_THR 0
#define UART_LSR 5
#define UART_LSR_THRE 0x20

/*CPU - bound, never yields.*/
static void spin(const char *name) {
  volatile unsigned long counter = 0;
  uart_puts(name);
  uart_puts(": start\n");
  while (counter < 1000000UL) {
    ++counter;
  }
  uart_puts(name);
  uart_puts(": done, counter = ");
  uart_put_dec((int64_t)counter);
  uart_puts("\n");
  process_exit(7);
}
static void spinner_a(void) { spin("spinner A"); }
static void spinner_b(void) { spin("spinner B"); }
static void spinner_c(void) { spin("spinner C"); }
void main(void) {
  static struct process p1;
  static struct process p2;
  static struct process p3;
  process_create(&p1, spinner_a);
  process_create(&p2, spinner_b);
  process_create(&p3, spinner_c);
  os_run();
}
