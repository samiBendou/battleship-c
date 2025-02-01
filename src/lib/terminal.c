#include <termios.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "terminal.h"

/* Use this variable to remember original terminal attributes. */
struct termios saved_attributes;

void reset_input_mode(void)
{
  tcsetattr(STDIN_FILENO, TCSANOW, &saved_attributes);
}

int set_input_mode(void)
{
  struct termios tattr;

  /* Make sure stdin is a terminal. */
  if (!isatty(STDIN_FILENO))
  {
    fprintf(stderr, "Not a terminal.\n");
    return -1;
  }

  /* Save the terminal attributes so we can restore them later. */
  tcgetattr(STDIN_FILENO, &saved_attributes);
  atexit(reset_input_mode);

  /* Set the funny terminal modes. */
  tcgetattr(STDIN_FILENO, &tattr);
  tattr.c_lflag &= ~(ICANON | ECHO); /* Clear ICANON and ECHO. */
  tattr.c_cc[VMIN] = 1;
  tattr.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &tattr);

  return 0;
}

void setup_stdout(void)
{
  printf("\e[?25l");          // Removes the caret
  printf("\033[1;1H\033[2J"); // Cleans the screen
  fflush(stdout);
}

void reset_terminal(void)
{
  printf("\e[?25h");
}

int setup_terminal(void)
{
  setvbuf(stdin, NULL, _IONBF, 0);

  if (set_input_mode() == -1)
  {
    return -1;
  }
  setup_stdout();

  return 0;
}

void read_input(struct TerminalInput *input)
{

  char buf;

  read(STDIN_FILENO, &buf, 1);
  if (buf != '\033')
  {
    input->type = INPUT_TEXT;
    input->data.text = buf;
    return;
  }

  read(STDIN_FILENO, &buf, 1);
  read(STDIN_FILENO, &buf, 1);

  switch (buf)
  {
  case 'A':
    input->type = INPUT_CTRL;
    input->data.ctrl = CTRL_UP;
    return;

  case 'B':
    input->type = INPUT_CTRL;
    input->data.ctrl = CTRL_DOWN;
    return;

  case 'C':
    input->type = INPUT_CTRL;
    input->data.ctrl = CTRL_RIGHT;
    return;

  case 'D':
    input->type = INPUT_CTRL;
    input->data.ctrl = CTRL_LEFT;
    return;

  default:
    return;
  }
}

void clear_terminal()
{
  printf("\033[1;1H\033[2J");
}

void draw_at(int x, int y, char symbol)
{
  printf("\033[%d;%dH", x + 1, y + 1);
  putchar(symbol);
}

void print_line(int x, char *str)
{
  printf("\033[%d;0H%s\n", x + 1, str);
}