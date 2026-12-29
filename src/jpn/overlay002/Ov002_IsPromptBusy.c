#include "../game/ov002_prompt.h"

int Ov002_IsPromptBusy(void) {
    return Ov002_IsScreenCommandBusy(SCREEN_PROMPT);
}
