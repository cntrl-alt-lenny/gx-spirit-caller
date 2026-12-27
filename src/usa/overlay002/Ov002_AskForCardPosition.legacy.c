#include "../game/ov002_prompt.h"

void Ov002_AskForCardPosition(int text, u32 copy, u32 faceUp) {
    Ov002_StartScreenCommand(
            SCREEN_PROMPT, PROMPT_POSITION, text, ((u32)(u16)faceUp << 16) | (u32)(u16)copy);
}
