#include "../game/ov002_prompt.h"

void Ov002_AskForNumber(int text, int secondText, int minimum, int maximum) {
    Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_NUMBER, text,
            ((u16)((minimum & 0xF) | 0x10 | ((u8)maximum << 8)) << 16) | (u16)secondText);
}
