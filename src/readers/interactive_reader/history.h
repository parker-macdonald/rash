#ifndef HISTORY_H
#define HISTORY_H

#include "lib/buffer.h"
#include "readers/interactive_reader/types.h"

int history_load_from_file(InteractiveReader *reader, const char *filename);

void history_clear(InteractiveReader *reader);

void history_print(const InteractiveReader *reader, int count);

void history_add(InteractiveReader *reader);

Buffer *history_curr(const InteractiveReader *reader);

void write_current_line_to_history_file(const InteractiveReader *self);

void clear_history_file(const InteractiveReader *self);

#endif
