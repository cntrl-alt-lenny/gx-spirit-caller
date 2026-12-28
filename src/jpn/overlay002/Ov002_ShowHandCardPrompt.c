#include "../game/ov002_prompt.h"

int Ov002_ShowHandCardPrompt(int text) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_HAND, text, 0);
}
