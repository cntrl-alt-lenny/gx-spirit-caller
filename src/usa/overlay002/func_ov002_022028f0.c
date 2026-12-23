#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 :6; u16 kind:6; u16 :4; };
extern char data_ov002_022cd314[];

extern int func_ov002_021c1e10(struct Self *self, int player, int index);
int func_ov002_022028f0(struct Self *self) {
    int kind = self->kind;
    int player = *(int *)data_ov002_022cd314;
    int index = *(int *)(data_ov002_022cd314 + 0x1c);
    if (!(kind != 0x12 && kind != 0x13 && kind != 0x14)) {
        if (data_ov002_022cf08c.players[player & 1].slots[index].card.id != 0) {
            if (data_ov002_022cf08c.players[player & 1].slots[index].active != 0) {
                if (func_ov002_021c1e10(self, player, index) != 0) return 1;
            }
        }
    }
    return 0;
}
