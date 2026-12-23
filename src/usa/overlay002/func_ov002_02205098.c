#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4;
    u16 pad4:6; u16 field6_9:9; u16 pad5:1;
} S021ff2c8;

/* The original caller also supplies a zero in r2 beyond the two fixed arguments. */
extern int func_ov002_021c2250(int self, int arg1, ...);
extern int func_ov002_021ff1d8(S021ff2c8 *p, int arg1);
int func_ov002_02205098(S021ff2c8 *self) {
    int i;
    u32 base;
    Ov002Slot *p;
    int offset;
    int side = self->side;
    if (data_ov002_022cf08c.players[side & 1].deckCount < 2) return 0;
    if (self->kind != 0x23) {
        p = data_ov002_022cf08c.players[side & 1].slots;
        for (i = 0, offset = 0, base = (u32)p; i <= 10; i++, p++, offset += 20) {
            if (p->card.id != 0 && self->field6_9 != ((Ov002Slot *)(base + offset))->card.index * 2 + ((Ov002Slot *)(base + offset))->card.player)
                return func_ov002_021c2250(side, i, 0) != 0;
        }
        return func_ov002_021ff1d8(self, side) != 0;
    }
    return 1;
}
