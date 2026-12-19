#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "builtins/builtin_funcs.h"
#include "lib/buffer.h"
#include "global.h"
#include "lib/error.h"

static const char *const CONFIG_HELP =
"Usage: config get|set|list KEY VALUE\n"
"\n"
"Set the config key to a value. Currently the only config keys are\n"
"`interactive.prompt` (which can be set to a shell expression which is a\n"
"string), and `interactive.history_file`.\n"
"For example:\n"
"`config set interactive.prompt 'LOGIN + \"@\" + HOST + \":\" + PPWD + (EUID == 0 ? \"#\" : \"$\") + \" \"`";

static Buffer *get_config(const char *key) {
  if (strcmp(key, "interactive.prompt") == 0) {
    return &instance.interactive_prompt;
  }

  if (strcmp(key, "interactive.history_file") == 0) {
    return &instance.interactive_reader.history_file;
  }

  error_f("config: no such key `%s`.\n", key);
  return NULL;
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

  if (!instance.interactive) {
    error("config: this rash instance is not interactive, cannot set shell configuraions.\n");
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "get") == 0) {
    const char *key = argv[2];
    
    if (key == NULL) {
      error("config: expected config key after `set`.\n");
      return EXIT_FAILURE;
    }
    
    const Buffer *value = get_config(key);

    if (value == NULL) {
      return EXIT_FAILURE;
    }

    printf("%.*s\n", (int)value->length, value->char_ptr);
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
    const char *new_value = argv[3];

    Buffer *old_value = get_config(key);

    // get config will print an error
    if (old_value == NULL) {
      return EXIT_FAILURE;
    }

    buffer_destroy(old_value);
    *old_value = buffer_from_cstr(new_value);
    return EXIT_SUCCESS;
  }

  if (strcmp(argv[1], "list") == 0) {
    printf(
      "interactive.prompt:\t%.*s\n"
      "interactive.history_file:\t%.*s\n",
      (int)instance.interactive_prompt.length,
      instance.interactive_prompt.char_ptr,
      (int)instance.interactive_reader.history_file.length,
      instance.interactive_reader.history_file.char_ptr
    );
    return EXIT_SUCCESS;
  }

  error_f("config: unknown subcommand `%s`, try `get`, `set`, `list`, or `--help`.\n", argv[1]);
  return EXIT_FAILURE;
}
