#include "../game/ov002_prompt.h"

int Ov002_AskForCoinChoice(int text) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_COIN, text, 0);
}
