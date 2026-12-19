#ifndef ACTION_UTILS_H
#define ACTION_UTILS_H

#include <stddef.h>
#include <stdint.h>
#include "lib/buffer.h"
#include "types.h"

// update the readers state (cursor pos, buffer offset, and active buffer
// pointer) with the new buffer (does not draw anything)
void update_active_buffer(InteractiveReader *reader, Buffer *buffer);

void copy_hist_buf_if_needed(InteractiveReader *reader);

size_t read_n_bytes(uint8_t *buf, size_t count);

uint8_t read_byte(void);

unsigned get_cursor_col(void);

void next_word(
    const Buffer *buffer,
    size_t offset,
    unsigned *out_char_count,
    size_t *out_index
);

void prev_word(
    const Buffer *buffer,
    size_t offset,
    unsigned *out_char_count,
    size_t *out_index
);

#endif
