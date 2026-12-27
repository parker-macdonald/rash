#include "generic_reader.h"

#include <stdlib.h>

#include "lib/buffer.h"
#include "readers/file_reader.h"
#include "readers/interactive_reader/interactive_reader.h"
#include "readers/interactive_reader/types.h"
#include "readers/one_shot_reader.h"

//
// functions that call from the v-table
//

const Buffer *generic_reader_read(GenericReader *self) {
  return self->read_line(self->reader_data);
}

void generic_reader_destroy(GenericReader *self) {
  self->destroy(self->reader_data);
}

//
// v-table implemenations for interactive reader
//

static const Buffer *interactive_reader_read_generic(void *reader_ptr) {
  return interactive_reader_read((InteractiveReader *)reader_ptr);
}

static void interactive_reader_destroy_generic(void *reader_ptr) {
  interactive_reader_destroy((InteractiveReader *)reader_ptr);
}

void generic_reader_from_interactive(GenericReader *out, InteractiveReader *interactive) {
  out->reader_data = interactive;
  out->destroy = interactive_reader_destroy_generic;
  out->read_line = interactive_reader_read_generic;
}

//
// v-table implemenations for file reader
//

static const Buffer *file_reader_read_generic(void *reader_ptr) {
  return file_reader_read((FileReader *)reader_ptr);
}

static void file_reader_destroy_generic(void *reader_ptr) {
  file_reader_destroy((FileReader *)reader_ptr);
  free(reader_ptr);
}

int generic_reader_from_file(GenericReader *out, const char *filepath) {
  FileReader *reader = malloc(sizeof(FileReader));

  if (file_reader_create(reader, filepath)) {
    free(reader);
    return -1;
  }

  out->reader_data = reader;
  out->read_line = file_reader_read_generic;
  out->destroy = file_reader_destroy_generic;

  return 0;
}

//
// v-table implemenations for one shot reader
//

static const Buffer *one_shot_reader_read_generic(void *reader_ptr) {
  return one_shot_reader_read((OneShotReader *)reader_ptr);
}

static void one_shot_reader_destroy_generic(void *reader_ptr) {
  one_shot_reader_destroy((OneShotReader *)reader_ptr);
  free(reader_ptr);
}

void generic_reader_one_shot(GenericReader *out, const Buffer *line) {
  OneShotReader *reader = malloc(sizeof(OneShotReader));

  one_shot_reader_create(reader, line);

  out->reader_data = reader;
  out->read_line = one_shot_reader_read_generic;
  out->destroy = one_shot_reader_destroy_generic;
}
