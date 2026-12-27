#include "../game/ov002_duel.h"

struct Ov002Self { unsigned short f0; unsigned short f2; unsigned short pad:2, blocked:1, rest:13; };
extern char data_ov002_022ce1a8[];

extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern int Ov002_DestroySlots(int a, int b);
int Ov002_ResolveDestroyJarAndTurnDragons(struct Ov002Self *self) {
    int mask, side, idx, shift;
    if (self->blocked) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        mask = 0;
        for (side = 0, shift = 0; side < 2; side++, shift += 16) {
            idx = 5;
            for (; idx < 10; idx++) {
                if (data_ov002_022cf08c.players[side & 1].slots[idx].card.id == 0x10ef && data_ov002_022cf08c.players[side & 1].slots[idx].active)
                    mask |= 1 << (idx + shift);
            }
        }
        Ov002_DestroySlots((int)self, mask);
        return mask ? 0x7f : 1;
    case 0x7f: {
        int side;
        Ov002Slot *card;
        char *base;
        int player, idx;
        for (side = 0; side < 2; side++) {
            player = data_ov002_022cf08c.turnPlayer ^ side;
            card = data_ov002_022cf08c.players[player & 1].slots;
            base = (char *)&data_ov002_022cf08c.players[player & 1];
            for (idx = 0; idx < 5; idx++) {
                if (card->card.id && *(unsigned short *)(base + 0x38) && *(unsigned short *)(base + 0x36) && Ov002_GetSlotType(player, idx) == 1)
                    Ov002_TryChangePosition(self, player, idx, 0, 0);
                card++;
                base += 20;
            }
        }
        return 1;
    }
    }
    return 0;
}
