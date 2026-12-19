#ifndef FILE_READER_H
#define FILE_READER_H

#include <stdio.h>

#include "lib/buffer.h"
#include "readers/generic_reader.h"

typedef struct {
  FILE *file;
  Buffer line;
  bool eof;
} FileReader;

int file_reader_create(FileReader *out, const char *filepath);

int file_reader_create_generic(GenericReader *out, const char *filepath);

const Buffer *file_reader_read(void *reader_ptr);

void file_reader_destroy(void *reader_ptr);


#endif
