#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; };
struct SelfDE04;

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern void func_ov002_0223dd14(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int func_ov002_02241b10(struct Self *self) {
    int ids[3];
    int i;
    int idx;
    switch (self->id) {
    case 0x138a:
        ids[0] = 0x1288;
        ids[1] = 0x129b;
        ids[2] = 0x12b8;
        break;
    case 0x18a4:
        ids[0] = 0x189e;
        ids[1] = 0x18a0;
        ids[2] = 0x189f;
        break;
    }
    for (i = 0; i < 3; i++) {
        idx = Ov002_FindLastInGraveById(self->player, ids[i]);
        if (idx >= 0) {
            Ov002CardWord *slots = data_ov002_022cf08c.players[self->player & 1].grave;
            func_ov002_0223dd14((struct SelfDE04 *)self, self->player, 0xe, slots[idx].index * 2 + slots[idx].player);
        } else {
            return -1;
        }
    }
    return 1;
}
