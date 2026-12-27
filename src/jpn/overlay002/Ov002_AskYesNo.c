#include "../game/ov002_prompt.h"

int Ov002_AskYesNo(int text) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_YES_NO, text, 0);
}
