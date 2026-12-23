#include "../game/ov002_duel.h"

extern int func_0202de48(int unused0);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021e277c(int arg0);
void func_ov002_021e282c(void) {
    int i;
    int j;
    for(i=0; i<2; i++) {
        u32 n;
        Ov002CardWord *p;
        int base;
        Ov002Player *s;
        int side = (data_ov002_022cf08c.turnPlayer ^ i) & 1;
        s = &data_ov002_022cf08c.players[side];
        n = 0;
        if (n < s->graveCount) {
        p = s->grave;
        base = side | 0x1c;
        do {
            if (func_0202de48(p->id) == 3) {
                func_ov002_021d46ac(0x3f, (u16)(base | (u16)((p->player + (p->index << 1)) << 6)), (u16)(side | 0x58), 0);
            }
        n++; p++;
        } while (n < s->graveCount);
        }
    }
    for(j=0; j<2; j++) {
        Ov002CardWord *p;
        int base;
        Ov002Player *s;
        int side;
        u32 n;
        side = data_ov002_022cf08c.turnPlayer ^ j;
        s = &data_ov002_022cf08c.players[side & 1];
        n = 0;
        if (n < s->deckCount) {
        p = s->deck;
        base = (side & 1) | 0x1a;
        do {
            if (p->id == 0x12a1 && func_ov002_021b3ef8(side, 11, 0x12a1, p->player + (p->index << 1))) {
                func_ov002_021d46ac(0x3f, (u16)(base | (u16)((p->player + (p->index << 1)) << 6)), (u16)(((1-side) & 1) | 0x5a), 0);
            }
        n++; p++;
        } while (n < s->deckCount);
        }
    }
    func_ov002_021d46ac(0x5b, 0, 0, 0);
    func_ov002_021e277c(data_ov002_022cf08c.turnPlayer);
    func_ov002_021e277c(1-data_ov002_022cf08c.turnPlayer);
}
