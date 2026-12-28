#include "../game/ov002_prompt.h"

#define PACK_NIBBLES(low, high) ((u8)((u8)((low) & 0xf) | ((u8)((high) & 0xf) << 4)))
#define PACK_BYTES(low, high) ((u16)((u8)(low) | ((u8)(high) << 8)))

int Ov002_AskForNumberWithStep(int text, int secondText, int minimum, int maximum, int step) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_NUMBER, text,
            (PACK_BYTES(PACK_NIBBLES(minimum, step), maximum) << 16) | (u16)secondText);
}
