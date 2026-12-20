#include "history.h"

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "lib/buffer.h"
#include "lib/error.h"
#include "lib/sys.h"
#include "lib/vector.h"
#include "readers/file_reader.h"
#include "readers/interactive_reader/types.h"

int history_load_from_file(InteractiveReader *reader, const char *filename) {
  FileReader file_reader;
  if (file_reader_create(&file_reader, filename)) {
    error_f("rash: could not open history file: %s: %s\n", filename, strerror(errno));
    return -1;
  }

  while (1) {
    const Buffer *line = file_reader_read(&file_reader);

    if (line == NULL) {
      break;
    }

    VECTOR_PUSH(reader->history, buffer_clone(line));
  }

  return 0;
}

void history_clear(InteractiveReader *reader) {
  VECTOR_DESTROY(reader->history);

  reader->history._capacity = 0;
  reader->history.length = 0;
  reader->history.data = NULL;

  reader->history_curr = 0;
}

void history_print(const InteractiveReader *reader, int count) {
  assert(count >= -1);

  if (count == 0) {
    return;
  }

  size_t i;

  if (count == -1) {
    i = 0;
  } else {
    i = (size_t)count;
  }

  for (; i < reader->history.length; i++) {
    printf(
        "%5zu  %.*s\n",
        i + 1,
        (int)reader->history.data[i].length,
        reader->history.data[i].char_ptr
    );
  }
}

void history_add(InteractiveReader *reader) {
  VECTOR_PUSH(reader->history, reader->buffer);
}

Buffer *history_curr(const InteractiveReader *reader) {
  assert(reader->history_curr < reader->history.length);

  return &reader->history.data[reader->history_curr];
}

void write_current_line_to_history_file(const InteractiveReader *self) {
  char *file_path = buffer_clone_to_cstr(&self->history_file);

  int fd = open(file_path, O_WRONLY | O_CREAT | O_APPEND, 0664);

  if (fd == -1) {
    error_f("rash: cannot open history file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  if (write_all(fd, self->buffer.void_ptr, self->buffer.length) == -1) {
    error_f("rash: cannot write history to file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  if (write(fd, "\n", 1) == -1) {
    error_f("rash: cannot write history to file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  if (close(fd) == -1) {
    error_f("rash: cannot close history file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  free(file_path);
}

void clear_history_file(const InteractiveReader *self) {
  char *file_path = buffer_clone_to_cstr(&self->history_file);

  int fd = open(file_path, O_WRONLY | O_CREAT | O_TRUNC, 0664);

  if (fd == -1) {
    error_f("rash: cannot open history file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  if (close(fd) == -1) {
    error_f("rash: cannot close history file: `%s`: %s\n", file_path, strerror(errno));
    free(file_path);
    return;
  }

  free(file_path);
}
