#include "../game/ov002_prompt.h"

int Ov002_ShowResultPrompt(void) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_RESULT, 0, 0);
}
