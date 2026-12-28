#ifndef GAME_OV002_EFFECT_ROWS_H_
#define GAME_OV002_EFFECT_ROWS_H_

#include "ov002_effect.h"

/* These handlers load the duel through byte labels. A typed duel base changes
 * the order in which the compiler adds the player and slot offsets. */
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];

enum { PLAYER_BYTES = 0x868, SLOT_BYTES = 0x14, FIRST_SLOT_OFFSET = 0x30 };
enum { MONSTER_SLOTS = 5 };

typedef struct {
    u32 id : 13;
    u32 : 19;
} SlotId;

int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
int Ov002_CanEffectDestroySlot(Ov002Effect *card, int side, int slot, int check);

#endif /* GAME_OV002_EFFECT_ROWS_H_ */
