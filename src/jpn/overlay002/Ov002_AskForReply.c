#include "../game/ov002_prompt.h"

int Ov002_AskForReply(int text, int replyMode) {
    return Ov002_StartScreenCommand(SCREEN_PROMPT, PROMPT_REPLY, text, replyMode);
}
