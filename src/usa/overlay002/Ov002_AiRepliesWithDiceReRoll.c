#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0 : 1; };
struct List { u16 f0; u16 f2; u16 f4; u16 count : 8; };

extern unsigned short Ov002_GetTargetSlot(struct List *list, int idx);
extern int Ov002_GetSlotCardId(int player, int kind);
extern int Card_IsNormalMonster(int);
extern int Card_IsArchfiend(int x);

int Ov002_AiRepliesWithDiceReRoll(struct Self *self, struct List *list)
{
    int i;

    if (list == 0) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        int v = Ov002_GetTargetSlot(list, i);
        int player = v & 0xff;
        int kind = ((u16)v >> 8) & 0xff;

        if (player == self->bit0 && kind <= 10) {
            int c = Ov002_GetSlotCardId(player, kind);
            if (Card_IsNormalMonster(c) == 0 && Card_IsArchfiend(c) != 0) {
                if ((data_ov002_022cf08c.players[player & 1].slots[kind].active & ~((data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 6) & 1)) & ~(((data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 1) | (data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 2)) & 1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
