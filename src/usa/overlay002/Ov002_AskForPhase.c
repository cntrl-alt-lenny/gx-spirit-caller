#include "../game/ov002_prompt.h"

int Ov002_AskForPhase(int phases) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_PHASE, 0xe7, phases);
}
