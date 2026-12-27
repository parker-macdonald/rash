#ifndef FILE_READER_H
#define FILE_READER_H

#include <stdio.h>

#include "lib/buffer.h"

typedef struct {
  FILE *file;
  Buffer line;
  bool eof;
} FileReader;

int file_reader_create(FileReader *out, const char *filepath);

const Buffer *file_reader_read(FileReader *self);

void file_reader_destroy(FileReader *self);


#endif
