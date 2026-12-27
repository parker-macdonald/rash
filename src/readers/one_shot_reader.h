#ifndef ONE_SHOT_READER_H
#define ONE_SHOT_READER_H

#include "lib/buffer.h"

typedef struct {
  Buffer line;
  bool has_read;
} OneShotReader;

// buffer `line` is cloned
void one_shot_reader_create(OneShotReader *out, const Buffer *line);

const Buffer *one_shot_reader_read(OneShotReader *self);

void one_shot_reader_destroy(OneShotReader *self);

#endif
