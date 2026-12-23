#include "ov002_core.h"

extern int data_ov002_022cf180[];
extern int func_0202b878(int id);
extern int func_ov002_021c33e4(int player, int side, int idx);

void func_ov002_02252a58(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)data_ov002_022cf180 + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot *row = (struct Ov002Slot *)((char *)data_ov002_022cf16c + b0 * 0x868 + 0x418);
        char *base = (char *)data_ov002_022cf16c + b0 * 0x868;
        do {
            if (func_0202b878(row->id) == 0x9 && func_ov002_021c33e4(player, player, idx) != 0) {
                func_ov002_02253458(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
