/*
 * Provided scaffold: the start-up code of a tape program.
 *
 * The OS starts a loaded program at its entry point, _start, on a stack
 * that the OS provides. _start calls main() and passes main's return
 * value to the exit system call: a program that returns from main()
 * ends like one that calls exit().
 */

    .section .text.init
    .globl _start
    .type _start, @function

_start:
    call main           # a0 = main's return value
    li a7, 0            # SYS_EXIT
    ecall
1:
    j 1b                # the OS never resumes a finished process
