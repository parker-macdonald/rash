#ifndef SYS_H
#define SYS_H

#include <stddef.h>
#include <signal.h>

#include "lib/buffer.h"
#include "lib/error.h"

#define signal_assert(sig, handler) rash_assert(signal((sig), (handler)) != SIG_ERR, "signal failed")
#define dup2_assert(fd1, fd2) rash_assert(dup2((fd1), (fd2)) != -1, "dup2 failed")
#define close_assert(fd) rash_assert(close(fd) != -1, "close failed")

Buffer getcwd_buffer(void);

// same as getcwd_buffer but $HOME is replaced by a tilde ~
Buffer get_pretty_cwd_buffer(void);

Buffer getlogin_buffer(void);

Buffer gethostname_buffer(void);

// returns 0 on success, -1 on failure
int getenv_buffer(const char *name, Buffer *out);

int write_all(int fd, const void *buf, size_t count);

#endif
