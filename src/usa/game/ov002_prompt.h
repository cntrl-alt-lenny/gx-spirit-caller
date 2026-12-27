#ifndef GAME_OV002_PROMPT_H_
#define GAME_OV002_PROMPT_H_

#include "game/types.h"
#include "game/ov002_screen.h"

/* The definition groups the last three words into one struct. Passing it by value
 * here adds stack copies. Prompt text can be a message number or formatted text. */
int Ov002_StartScreenCommand(int command, int args, int text, int options);

#endif /* GAME_OV002_PROMPT_H_ */
