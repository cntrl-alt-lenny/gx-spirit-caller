#include "../game/ov002_prompt.h"

void Ov002_AskBetweenDieRolls(int text, u32 count, u32 rollMask) {
    Ov002_StartScreenCommand(
            SCREEN_PROMPT, PROMPT_DIE, text, ((u32)(u16)rollMask << 16) | (u32)(u16)count);
}
