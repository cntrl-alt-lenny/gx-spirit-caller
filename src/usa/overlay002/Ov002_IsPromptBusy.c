#include "../game/ov002_prompt.h"

extern int Ov002_IsScreenCommandBusy(int screen);

int Ov002_IsPromptBusy(void) {
    return Ov002_IsScreenCommandBusy(SCREEN_PROMPT);
}
