#include "game/ov002_duel.h"

typedef struct { unsigned short f0; unsigned short bit:1; unsigned short pad:5; unsigned short kind:6; unsigned short rest:4; } Card021c1e44;
extern int func_0202eac8(int);
extern int func_ov002_021bc000(int player, int (*fn)(int));
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021e276c(int player, int a, int b, int c);

extern struct { int player; char pad[24]; int index; char pad2[8]; int value; } data_ov002_022cd3f4;
int func_ov002_02234350(Card021c1e44 *self) {
    if ((unsigned short)(self->kind + 0xffee) <= 1 && func_ov002_021bc000(self->bit, func_0202eac8)) {
        unsigned flags = data_ov002_022cf16c.flags;
        if ((~flags & (flags >> 1)) & 1) {
            int player = data_ov002_022cd3f4.player;
            int index = data_ov002_022cd3f4.index;
            Ov002Slot *slot = &data_ov002_022cf16c.players[player & 1].slots[index];
            if (data_ov002_022cd3f4.value == slot->card.index * 2 + slot->card.player &&
                data_ov002_022cf16c.players[player & 1].slots[index].active != 0 &&
                func_ov002_021c1e44(self, player, index) == 0) {
                func_ov002_021d479c((data_ov002_022cd3f4.player ? 0x8000 : 0) | 0x20, data_ov002_022cd3f4.index, 0, 0);
                return 0;
            }
        }
    }
    func_ov002_021e276c(self->bit, self->f0, 1, 0);
    return 0;
}
