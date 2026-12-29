#include "../game/ov002_turn.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_field_selection.h"

enum { SCREEN_FIELD_SELECTION = 3 };

int Ov002_RunFieldSelectionScreen(void) {
    if (Ov002_IsScreenCommandBusy(SCREEN_FIELD_SELECTION) != 0) {
        return 1;
    }
    if (DUEL.selectionKind != 0) {
        if (DUEL.selectionActive == 0) {
            DUEL.selectionActive = 1;
            Ov002_StartScreenCommand(SCREEN_FIELD_SELECTION, 0, 0, 0);
        }
        return 1;
    }
    DUEL.selectionActive = 0;
    return 0;
}
