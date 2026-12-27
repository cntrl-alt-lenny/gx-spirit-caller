#include "../game/ov002_prompt.h"

int Ov002_AskForMonsterType(int text, int typeMask) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_TYPE, text, typeMask);
}
