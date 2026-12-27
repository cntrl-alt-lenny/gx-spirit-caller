#include "../game/ov002_duel.h"

struct Node0223def4 {
    u16 f0;
    u16 player:1; u16 rest2:15;
    u16 f4;
    u16 low6:8; u16 count:8;
    u16 arr8[5];
    u16 f18;
};
extern char data_ov002_022ce1a8[];

extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);
int Ov002_ResolvePotOfAvarice(struct Node0223def4 *self) {
    int i;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        for (i = 0; i < self->count; i++) {
            if (Ov002_FindInGrave(self->player, Ov002_GetTargetCopy(self, i)) < 0)
                return 0;
        }
        return 0x7f;
    case 0x7f:
        if (self->count) {
            i = Ov002_FindInGrave(self->player, Ov002_GetTargetCopy(self, self->count - 1));
            if (i >= 0) {
                Ov002CardWord *p = data_ov002_022cf08c.players[self->player & 1].grave;
                Ov002_QueueMoveCopyGraveToDeck(self->player, p[i].index * 2 + p[i].player, 1);
            }
            self->count = (u16)(self->count + 0xffff);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->player);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(self->player, 2);
        return 0;
    }
    return 0;
}
