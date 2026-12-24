#include "../game/ov002_duel.h"

struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad4; u16 count:8; u16 rest6:8; } Obj;

extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern int Ov002_GetSlotController(int, int, int);
int func_ov002_0228b7b8(Obj *self, Obj *other)
{
    int i;
    int side, slot, id;
    int pair;
    if (other == 0) return 0;
    if (other->side == self->side) return 0;
    for (i = 0; i < other->count; i++) {
        pair = Ov002_GetTargetSlot((struct node *)other, i);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (side == self->side && slot <= 4) {
            id = data_ov002_022cf08c.players[side & 1].slots[slot].card.id;
            if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0) {
                if (Ov002_GetSlotController(side, slot, 1) == self->side) return 1;
            }
        }
    }
    return 0;
}
