#include "raw_mode.h"

#include <termios.h>
#include <unistd.h>

static struct termios oldt = {0};

void enable_raw_mode(void) {
  // she turned me into a newt!
  struct termios newt = {0};

  tcgetattr(STDIN_FILENO, &oldt);

  newt = oldt;

  /*
    from the man page (cfmakeraw() is not in posix so im not using it):
    Raw mode
       cfmakeraw() sets the terminal to something like the "raw" mode of
       the old Version 7 terminal driver: input is available character by
       character, echoing is disabled, and all special processing of
       terminal input and output characters is disabled.  The terminal
       attributes are set as follows:
  */
  newt.c_iflag &= ~(tcflag_t)(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
  newt.c_oflag &= ~(tcflag_t)(OPOST);
  newt.c_cflag |=  (tcflag_t)(CS8);
  newt.c_lflag &= ~(tcflag_t)(ECHO | ICANON | IEXTEN | ISIG);
  
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt);
}

void disable_raw_mode(void) {
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}
