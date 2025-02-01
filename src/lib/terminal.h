#ifndef TERMINAL_H
#define TERMINAL_H

enum TerminalInputType
{
  INPUT_CTRL = 0,
  INPUT_TEXT
};

enum TerminalInputControl
{
  CTRL_UP = 0,
  CTRL_DOWN,
  CTRL_LEFT,
  CTRL_RIGHT
};

union TerminalInputData
{
  enum TerminalInputControl ctrl;
  char text;
};

struct TerminalInput
{
  enum TerminalInputType type;
  union TerminalInputData data;
};

void reset_input_mode(void);
int set_input_mode(void);
void setup_stdout(void);

int setup_terminal(void);
void reset_terminal(void);
void clear_terminal();
void read_input(struct TerminalInput *input);
void draw_at(int x, int y, char symbol);
void print_line(int x, char *str);

#endif