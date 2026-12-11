/*
 * Provided scaffold: one tape header (image.h), assembled by the tape
 * builder with the values it read from the program's ELF file:
 *
 *   NAME          "hello"   the command name (at most 16 characters)
 *   LOAD_ADDR     address the program was linked for
 *   ENTRY_OFFSET  _start - LOAD_ADDR
 *   FILE_SIZE     size of the objcopy -O binary output
 *   BSS_SIZE      __load_end - LOAD_ADDR - FILE_SIZE
 *
 * The assembler refuses a name that is too long (.org cannot move
 * backwards) and a program that does not fit into the load region.
 */

#define REGION_SIZE 0x100000

    .section .data
    .ascii "BVS1"               /*  0: magic */
    .ascii NAME                 /*  4: name ... */
    .org 20, 0                  /*     ... zero-padded to 16 bytes */
    .org 24, 0                  /* 20: padding */
    .quad LOAD_ADDR             /* 24 */
    .quad ENTRY_OFFSET          /* 32 */
    .quad FILE_SIZE             /* 40 */
    .quad BSS_SIZE              /* 48 */

    .if FILE_SIZE + BSS_SIZE > REGION_SIZE
    .error "program does not fit into the load region"
    .endif
