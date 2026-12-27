#include "file_reader.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "lib/buffer.h"


const Buffer *file_reader_read(FileReader *self) {
  buffer_clear(&self->line);

  if (self->eof) {
    return NULL;
  }

  while(1) {
    int c = fgetc(self->file);

    if (c == '\n') {
      // don't spit out empty lines
      if (self->line.length == 0) {
        continue;
      }

      return &self->line;
    }

    if (c == EOF) {
      if (self->line.length == 0) {
        return NULL;
      }

      self->eof = true;
      return &self->line;
    }

    // don't capture control characters
    if (iscntrl(c)) {
      continue;
    }

    buffer_append(&self->line, (uint8_t)c);
  }
}

void file_reader_destroy(FileReader *self) {
  if (fclose(self->file) == EOF) {
    perror("fclose");
  }

  buffer_destroy(&self->line);
}

int file_reader_create(FileReader *out, const char *filepath) {
  FILE *fp = fopen(filepath, "r");

  if (fp == NULL) {
    return -1;
  }

  out->file = fp;
  out->eof = false;
  out->line = buffer_create(0);

  return 0;
}

