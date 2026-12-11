#ifndef BVS1_IMAGE_H
#define BVS1_IMAGE_H

#include <stdint.h>

/*
 * Provided scaffold: the program image format on the tape.
 *
 * A tape is a sequence of entries. Each entry is one header followed by
 * file_size bytes of program content (code and initialized data, as
 * objcopy -O binary writes them). A header whose magic is all zero ends
 * the tape.
 *
 *   offset  size  field
 *        0     4  magic         "BVS1"
 *        4    16  name          command name, zero-padded
 *       20     4  (padding)     zero; aligns the 8-byte fields
 *       24     8  load_addr     where the program was linked to run
 *       32     8  entry_offset  first instruction, relative to load_addr
 *       40     8  file_size     bytes on the tape after this header
 *       48     8  bss_size      bytes the loader must set to zero after
 *                               the file content
 *   56 bytes in total; all numbers little-endian.
 *
 * Programs are static images linked for one fixed address, the start of
 * the load region. The loader does not relocate anything.
 */

#define IMAGE_MAGIC "BVS1"
#define IMAGE_NAME_LEN 16

struct image_header {
    char magic[4];
    char name[IMAGE_NAME_LEN];
    uint32_t padding;
    uint64_t load_addr;
    uint64_t entry_offset;
    uint64_t file_size;
    uint64_t bss_size;
};

/* The one load region: one loaded program at a time. */
#define LOAD_REGION_START 0x80400000UL
#define LOAD_REGION_SIZE  0x00100000UL      /* 1 MiB */

#endif
