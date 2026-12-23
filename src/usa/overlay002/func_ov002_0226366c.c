#include "../game/ov002_duel.h"

extern int func_ov002_021c97ac(int player, int kind, int index);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);

int func_ov002_0226366c(int player) {
    int i;
    for (i = 0; i < 2; i++) {
        int j;
        int id = player ^ i;
        Ov002Player *bank = &data_ov002_022cf08c.players[id & 1];
        for (j = bank->removedCount - 1; j >= 0; j--) {
            Ov002CardWord *f = &bank->removed[j];
            if (f->id == 0x16be && f->used == 0 && f->unk20 == 0 && func_ov002_021c97ac(id, 15, j)) {
                unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0x4f0000 | 0xa000000 | (unsigned short)f->id;
                if (func_ov002_021e2fc4(packed, (unsigned short)(f->index * 2 + f->player), 0))
                    return 0;
            }
        }
    }
    return 1;
}
