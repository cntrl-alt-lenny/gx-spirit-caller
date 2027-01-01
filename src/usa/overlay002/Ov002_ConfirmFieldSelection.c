#include "../game/ov002_board_selection.h"
#include "../game/ov002_buttons.h"
#include "../game/ov002_field_selection.h"

enum { PICK_TARGET = 11, PICK_DRAW = 12 };  /* PICK_DRAW is read by Ov002_RunDrawPhase */
enum { SOUND_DECIDE = 0x3a };

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

/* Picks the card under the cursor. A draw makes no sound here. */
void Ov002_ConfirmFieldSelection(Ov002ActionMenu *menu) {
    int isDraw = Ov002_IsDrawSelectionActive(&menu->active);
    Ov002Selection cursor;

    cursor.raw = gOv002_BoardView_MarkersBase.cursor.raw;
    int action = isDraw ? PICK_DRAW : PICK_TARGET;
    Ov002_RecordSelectedAction(cursor.location.player, cursor.location.area, cursor.location.index,
            action);
    if (gOv002_DuelScene.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(menu, 0);
    if (isDraw == 0) {
        Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
    }
}
