#ifndef GAME_OV002_PROMPT_H_
#define GAME_OV002_PROMPT_H_

#include "game/types.h"
#include "game/ov002_screen.h"

/* The definition groups the last three words into one struct. Passing it by value
 * here adds stack copies. Each command reads the words in its own way: a prompt takes the mode, the
 * text (a message number or formatted text) and the options. */
int Ov002_StartScreenCommand(int command, int first, int second, int third);

#endif /* GAME_OV002_PROMPT_H_ */
