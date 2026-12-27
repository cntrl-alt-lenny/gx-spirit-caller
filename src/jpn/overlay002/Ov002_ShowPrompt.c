#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"

void Ov002_ShowPrompt(int player, int text) {
    if (PLAYER_TYPE[player] != 0) {
        return;
    }
    Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_MESSAGE, text, 0);
}
