#include "../game/ov002_duel.h"

struct Node0223def4 {
    u16 f0;
    u16 player:1; u16 rest2:15;
    u16 f4;
    u16 low6:8; u16 count:8;
    u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int mode; u32 mask; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_FindCard(int id);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int id, int flag);
extern int Card_IsFusion(int unused0);
extern void Ov002_QueueDeckShuffle(int arg0);
int func_ov002_0222a2f0(struct Node0223def4 *self) {
    int id, packed, player, index;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        data_ov002_022ce1a8.mask = 0;
    case 0x7f:
        if (self->count != 0) {
            id = Ov002_GetTargetCopy(self, self->count - 1);
            packed = Ov002_FindCard(id);
            player = (unsigned char)packed;
            index = (u16)((u32)packed >> 16);
            if (index >= 0) {
                Ov002_QueueMoveCopyGraveToDeck(player, id, 1);
                if (Card_IsFusion(data_ov002_022cf08c.records[id].id) == 0)
                    data_ov002_022ce1a8.mask |= 1 << player;
            }
            self->count--;
            return 0x7f;
        }
        if (data_ov002_022ce1a8.mask & (1 << self->player))
            Ov002_QueueDeckShuffle(self->player);
        if (data_ov002_022ce1a8.mask & (1 << (1 - self->player)))
            Ov002_QueueDeckShuffle(1 - self->player);
        return 0;
    default:
        return 0;
    }
}
