#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "builtins/builtin_funcs.h"
#include "lib/buffer.h"
#include "global.h"
#include "lib/error.h"

static const char *const CONFIG_HELP =
"Usage: config get|set KEY VALUE\n"
"Set the config key to a value. Currently the only config key is `interactive.prompt`\n"
"which can be set to a shell expression (which is a string).\n"
"For example:\n"
"`config set interactive.prompt 'LOGIN + \"@\" + HOST + \":\" + PPWD + (EUID == 0 ? \"#\" : \"$\") + \" \"`";

static const Buffer *get_config(const char *key) {
  if (strcmp(key, "interactive.prompt") == 0) {
    if (!instance.interactive) {
      error("config: this rash instance is not interactive, cannot get `interactive.prompt`.\n");
      return NULL;
    }

    return &instance.interactive_prompt;
  }

  if (strcmp(key, "interactive.history_file") == 0) {
    if (!instance.interactive) {
      error("config: this rash instance is not interactive, cannot get `interactive.history_file`.\n");
      return NULL;
    }

    return &instance.interactive_reader.history_file;
  }

  error_f("config: no such key `%s`.\n", key);
  return NULL;
}

static int set_config(const char *key, const char *value) {
  Buffer value_buf = buffer_from_cstr(value);

  if (strcmp(key, "interactive.prompt") == 0) {
    buffer_destroy(&instance.interactive_prompt);
    instance.interactive_prompt = value_buf;
    return EXIT_SUCCESS;
  }

  if (strcmp(key, "interactive.history_file") == 0) {
    buffer_destroy(&instance.interactive_reader.history_file);
    instance.interactive_reader.history_file = value_buf;
    return EXIT_SUCCESS;
  }

  error_f("config: no such config key `%s`.\n", key);
  return EXIT_FAILURE;
}

int builtin_config(char *const *argv) {
  if (argv[1] == NULL) {
    puts(CONFIG_HELP);
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "--help") == 0) {
    puts(CONFIG_HELP);
    return EXIT_SUCCESS;
  }

  if (strcmp(argv[1], "get") == 0) {
    const char *key = argv[2];
    
    const Buffer *value = get_config(key);

    if (value == NULL) {
      return EXIT_FAILURE;
    }

    buffer_print(value);
    putchar('\n');
    return EXIT_SUCCESS;
  }

  if (strcmp(argv[1], "set") == 0) {
    if (argv[2] == NULL) {
      error("config: expected config key after `set`.\n");
      return EXIT_FAILURE;
    }

    if (argv[3] == NULL) {
      error_f("config: expected value after config key `%s`.\n", argv[2]);
      return EXIT_FAILURE;
    }

    const char *key = argv[2];
    const char *value = argv[3];

    return set_config(key, value);
  }

  error_f("config: unknown subcommand `%s`, try `get`, `set`, or `--help`.\n", argv[1]);
  return EXIT_FAILURE;
}
