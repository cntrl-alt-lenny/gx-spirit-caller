#include "../game/ov002_turn.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_FIELD_SELECTION = 3 };
extern int Ov002_IsScreenCommandBusy(int screen);

int Ov002_RunFieldSelectionScreen(void) {
    if (Ov002_IsScreenCommandBusy(SCREEN_FIELD_SELECTION) != 0) {
        return 1;
    }
    if (DUEL.selectionKind == 0) {
        goto cleared;
    }
    if (DUEL.selectionActive != 0) {
        goto busy;
    }
    DUEL.selectionActive = 1;
    Ov002_StartScreenCommand(SCREEN_FIELD_SELECTION, 0, 0, 0);
busy:
    return 1;
cleared:
    DUEL.selectionActive = 0;
    return 0;
}
