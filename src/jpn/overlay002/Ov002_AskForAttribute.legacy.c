#include "../game/ov002_prompt.h"

void Ov002_AskForAttribute(int text, u32 low, u32 high) {
    Ov002_StartScreenCommand(
            SCREEN_PROMPT, PROMPT_ATTRIBUTE, text, ((u32)(u16)high << 16) | (u32)(u16)low);
}
