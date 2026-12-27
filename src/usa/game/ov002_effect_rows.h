#ifndef GAME_OV002_EFFECT_ROWS_H_
#define GAME_OV002_EFFECT_ROWS_H_

#include "game/types.h"

/* These handlers load the duel through byte labels. A typed duel base changes
 * the order in which the compiler adds the player and slot offsets. */
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];

enum { PLAYER_BYTES = 0x868, SLOT_BYTES = 0x14, FIRST_SLOT_OFFSET = 0x30 };
enum { MONSTER_SLOTS = 5 };

typedef struct {
    u32 id : 13;
    u32 : 19;
} SlotId;

/* Prefix of Ov002Effect through the first target word. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 : 10;
    u16 : 2;
    u16 effectNegated : 1;
    u16 : 13;
    u16 counts;
    u16 firstTarget;
} SourceEffect;

int Ov002_IsTargetStillThere(SourceEffect *self, int idx, int *out);
int func_ov002_021c1e10(SourceEffect *card, int side, int slot);
int func_ov002_021c1d64(SourceEffect *effect, int player, int slot);
int func_ov002_021c1fa4(SourceEffect *card, int side, int slot, int check);

#endif /* GAME_OV002_EFFECT_ROWS_H_ */
