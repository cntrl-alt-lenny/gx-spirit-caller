/* Interior labels at the same member of each duel slot. */
#ifndef GAME_OV002_SLOT_ROWS_H_
#define GAME_OV002_SLOT_ROWS_H_

#include "ov002_player.h"

typedef struct {
    u16 faceUp;
    char pad2[sizeof(Ov002Slot) - sizeof(u16)];
} Ov002SlotFace;

typedef struct {
    Ov002SlotFace slots[12];
    char padF0[sizeof(Ov002Player) - 12 * sizeof(Ov002Slot)];
} Ov002FaceUpRow;

#endif
