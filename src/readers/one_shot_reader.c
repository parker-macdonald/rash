#include "one_shot_reader.h"

#include <stdbool.h>
#include <stddef.h>

#include "lib/buffer.h"

void one_shot_reader_create(OneShotReader *out, const Buffer *line) {
  out->line = buffer_clone(line);
  out->has_read = false;
}

const Buffer *one_shot_reader_read(OneShotReader *self) {
  if (self->has_read) {
    return NULL;
  }

  self->has_read = true;
  return &self->line;
}

void one_shot_reader_destroy(OneShotReader *self) {
  buffer_destroy(&self->line);
}
