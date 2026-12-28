#include "../game/ov002_buttons.h"

enum { PICK_TARGET = 11, PICK_DRAW = 12 };  /* PICK_DRAW is read by Ov002_RunDrawPhase */
enum { SOUND_DECIDE = 0x3a };

/* A label 0x500 bytes into gOv002_BoardView; the original reads the board's cursor through it. */
extern struct { char pad0[0x90]; Ov002Selection cursor; } data_ov002_022d1830;
extern int Ov002_IsKind1SelectionActive(unsigned short *active);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, unsigned short active);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

/* Picks the card under the cursor. A draw makes no sound here. */
void Ov002_ConfirmFieldSelection(Ov002ActionMenu *menu) {
    int isDraw = Ov002_IsKind1SelectionActive(&menu->active);
    Ov002Selection cursor;

    cursor.raw = data_ov002_022d1830.cursor.raw;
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
