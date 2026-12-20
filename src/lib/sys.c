#include "lib/sys.h"

#include <errno.h>
#include <pwd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <stdlib.h>

#include "lib/buffer.h"
#include "lib/error.h"

Buffer getcwd_buffer(void) {
  Buffer buffer = buffer_create(16);

  char *cwd = getcwd(buffer.char_ptr, buffer._capacity);

  while (cwd == NULL) {
    if (errno != ERANGE) {
      rash_panic();
    }

    buffer_grow_to(&buffer, buffer._capacity * 2);

    cwd = getcwd(buffer.char_ptr, buffer._capacity);
  }

  if (buffer.char_ptr != NULL) {
    buffer.length = strlen(buffer.char_ptr);
  }

  return buffer;
}

Buffer get_pretty_cwd_buffer(void) {
  Buffer cwd = getcwd_buffer();

  const char *home = getenv("HOME");

  if (home != NULL && buffer_starts_with_cstr(&cwd, home)) {
    size_t home_len = strlen(home);

    buffer_remove_n(&cwd, 0, home_len);
    buffer_insert(&cwd, 0, '~');
  }

  return cwd;
}

Buffer getlogin_buffer(void) {
  struct passwd *p = getpwuid(geteuid());

  if (p == NULL) {
    return buffer_create(0);
  }

  return buffer_from_cstr(p->pw_name);
}

Buffer gethostname_buffer(void) {
  struct utsname name;
  // this function only fails if name is an invalid pointer, and &name isn't
  (void)uname(&name);

  return buffer_from_cstr(name.nodename);
}

int getenv_buffer(const char *name, Buffer *out) {
  const char *value = getenv(name);

  if (value == NULL) {
    return -1;
  }

  *out = buffer_from_cstr(value);
  return 0;
}

int write_all(int fd, const void *buf, size_t count) {
  size_t written = 0;

  while (written != count) {
    ssize_t wrote = write(fd, (const char *)buf + written, count - written);

    if (wrote == -1) {
      return -1;
    }

    written += (size_t)wrote;
  }

  return 0;
}
