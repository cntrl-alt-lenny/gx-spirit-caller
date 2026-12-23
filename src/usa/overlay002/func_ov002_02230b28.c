#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0:1; u16 pad:15; u16 low:6; u16 key:9; u16 high:1; };
extern int data_ov002_022cd314[];
extern int data_ov002_022cd340[];
extern int data_ov002_022cd344[];
extern int data_ov002_022cd34c[];

extern int func_ov002_021d6718(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
int func_ov002_02230b28(struct Ov002Self *self) {
    int which;
    if (data_ov002_022cd314[14] == self->key) which = 1; else which = 0;
    int player = *(int *)((char *)data_ov002_022cd340 + which * 0x38);
    int idx = *(int *)((char *)data_ov002_022cd344 + which * 0x38);
    Ov002CardWord *f = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (*(int *)((char *)data_ov002_022cd34c + which * 0x38) == f->index * 2 + f->player) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value == 0)
            func_ov002_021d6718(self, player, idx, 0, 1);
    }
    return 0;
}
