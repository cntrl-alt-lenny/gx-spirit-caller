#ifndef GAME_OV002_EFFECT_ROWS_H_
#define GAME_OV002_EFFECT_ROWS_H_

#include "ov002_effect.h"
#include "ov002_duel_bytes.h"

extern char gOv002_Duel_SlotActive[];

enum { PLAYER_BYTES = 0x868, SLOT_BYTES = 0x14, FIRST_SLOT_OFFSET = 0x30 };
enum { MONSTER_SLOTS = 5 };

typedef struct {
    u32 id : 13;
    u32 : 19;
} SlotId;

#endif /* GAME_OV002_EFFECT_ROWS_H_ */
