#include "../game/ov002_duel.h"

struct Node0223def4 {
    u16 pad0;
    u16 player:1;
    u16 pad2:15;
    u16 pad4;
    u16 low:8;
    u16 count:8;
    u16 arr8[5];
    u16 f18;
};

extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);
int Ov002_ResolveShuffleOpponentGraveTargets(struct Node0223def4 *self) {
    if (self->count) {
        int copy = Ov002_GetTargetCopy(self, self->count - 1);
        int index = Ov002_FindInGrave(1 - self->player, copy);
        if (index >= 0) {
            int player = 1 - self->player;
            Ov002CardWord *p = data_ov002_022cf08c.players[player & 1].grave;
            Ov002_QueueMoveCopyGraveToDeck(player, p[index].index * 2 + p[index].player, 1);
        }
        self->count = (u16)(self->count + 0xffff);
        return 0x80;
    }
    Ov002_QueueDeckShuffle(1 - self->player);
    return 0;
}
