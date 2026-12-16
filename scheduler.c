/*
 * Exercise 06: the scheduling decision. You write schedule().
 *
 * The provided libkernel.a calls schedule() whenever the running process
 * gives up the CPU (timer interrupt, exit, unexpected trap) and
 * once in os_run() for the first start. scheduler.h describes the
 * arguments and what the function must return.
 */

#include <stddef.h>

#include "scheduler.h"

struct process *schedule(struct process *const table[], unsigned int count,
                         struct process *current) {
  if (count == 0) {
    return NULL;
  }

  unsigned int start = 0;

  if (current != NULL) {
    for (unsigned int i = 0; i < count; i++) {
      if (table[i] == current) {
        start = (i + 1) % count;
        break;
      }
    }
  }

  for (unsigned int offset = 0; offset < count; offset++) {
    struct process *p = table[(start + offset) % count];
    if (p != NULL && p->state == READY) {
      return p;
    }
  }

  return NULL;
}
