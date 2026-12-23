#include "../game/ov002_duel.h"

extern char data_ov002_022cf0cc[];
extern unsigned int func_0202b86c(int id);
extern int func_0202e1e0(int x);
int func_ov002_021c2544(int player, int slot, int id) {
    if (id == 0) return 0;
    if (slot >= 5 && slot < 10) {
        if (func_0202e1e0(id)) return 1;
    }
    if (func_0202b86c(id) == 3) {
        if (slot <= 4) return 0;
        if (slot > 10) return 1;
        return data_ov002_022cf08c.players[player & 1].slots[slot].active != 0;
    }
    switch (id) {
    case 0x1231: case 0x1238: case 0x13ea: case 0x1514:
    case 0x1980: case 0x1a18: case 0x1a69:
        if (slot >= 5 && slot < 10) {
            int pos = slot * 20;
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active) {
                u32 flags = *(u32 *)(data_ov002_022cf0cc + (player & 1) * 0x868 + pos);
                if (!(((flags >> 1) | (flags >> 2)) & 1)) return 1;
            }
        }
        break;
    }
    return 0;
}
