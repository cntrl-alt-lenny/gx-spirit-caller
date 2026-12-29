#include "../game/ov008_core.h"

/* Closes that script; the pack is open now, and the cursor goes to its first card. */
void Ov008_EndOpeningScript(void) {
    Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) & ~SHARED_FLAG_OPENING);
    Script_Close(gOv008_Info.opening);
    MARK_OPENED(CHOSEN_COPY);
    gOv008_OpeningPage.card = 1;
    gOv008_OpeningPage.timer = 0;
}
