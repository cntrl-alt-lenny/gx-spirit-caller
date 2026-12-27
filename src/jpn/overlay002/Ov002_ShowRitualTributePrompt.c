#include "../game/ov002_prompt.h"

int Ov002_ShowRitualTributePrompt(int text, int level) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_RITUAL, text, level);
}
