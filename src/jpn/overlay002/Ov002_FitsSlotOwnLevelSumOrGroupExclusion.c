#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 f0;
    u16 b0 : 1;
};

extern char data_ov002_022ce1a8[];

extern int func_ov002_021c1d64(struct Ov002Self *self, int player, int idx);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanCompleteLevelSumFromSlots(int a, int b);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsDestinyHero(int id);

int Ov002_FitsSlotOwnLevelSumOrGroupExclusion(struct Ov002Self *self, int player, int idx) {
    Ov002CardWord *slot;
    u16 f0;

    if (player != self->b0) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }

    slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (slot->id == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) {
        return 0;
    }

    f0 = self->f0;
    switch (f0) {
        case 0x14c1: {
            int r;
            int j;
            int count = 0;
            Ov002Slot *row;

            r = Ov002_GetSlotLevel(player, idx);
            if (r == 0) {
                return 0;
            }

            row = data_ov002_022cf08c.players[player & 1].slots;
            for (j = 0; j <= 4; j++, row++) {
                if (idx == j) {
                    continue;
                }
                if (row->card.id != 0) {
                    u16 result = (u16)Ov002_GetSlotLevel(player, j);
                    unsigned int v = *(unsigned int *)(data_ov002_022ce1a8 + 0x494) + count;
                    u16 *dst = (u16 *)(data_ov002_022ce1a8 + ((v << 25) >> 24));
                    *(u16 *)((char *)dst + 0x400 + 0x98) = result;
                    count++;
                }
            }

            return Ov002_CanCompleteLevelSumFromSlots(count - 1, *(u16 *)((char *)self + 0xc) - r);
        }
        case 0x1a05: {
            u16 gate = data_ov002_022cf08c.players[player & 1].slots[idx].active;
            if (gate != 0) {
                return Card_IsDestinyHero(Ov002_GetSlotCardId(player, idx)) == 0 ? 1 : 0;
            }
            return 1;
        }
        default:
            return 1;
    }
}
