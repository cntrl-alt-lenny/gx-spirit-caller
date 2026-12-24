#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int phase; };

extern struct State data_ov002_022ce1a8;

extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
/* The 0x7f path forwards r1 as in func_ov002_02232a70. */
extern int func_ov002_02214630(void *x, int arg);
extern void func_ov002_0226ae00(int a, int b, int c, int d);

int func_ov002_0222f9ac(struct Self *self, int arg) {
    Ov002CardWord *card;
    u32 i;

    switch (data_ov002_022ce1a8.phase) {
    case 0x80:
        i = 0;
        if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
            do {
                card = &data_ov002_022cf08c.players[(u32)self->side & 1].hand[i];
                if (Ov002_SlotHasEffectValue(self->side, 11, 0x12a1, card->index * 2 + card->player) == 0) {
                    func_ov002_0226ae00(self->side, 1, 0, 0);
                    return 0x7f;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
        return 0;
    case 0x7f:
        return func_ov002_02214630(self, arg);
    default:
        return 0;
    }
}
