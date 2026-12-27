#include "../game/ov002_prompt.h"

int Ov002_AskForDieFaces(int text, int count) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_DIE, text, (u16)count | 0xFF0000);
}
