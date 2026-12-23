#include "game/ov002_duel.h"
#include "ov002_core.h"

struct Hdr8a14 {
    u16 f0;
    u16 b0 : 1;
};

extern int func_0202b878(int x);
extern int func_ov002_021c23ac(int a, int b);
extern int func_ov002_021c8940(int player, int slot);
extern int func_ov002_021ca5bc(int x);

int func_ov002_021f8a14(u32 a, int b, int c) {
    int r;
    if (a != (*(struct Hdr8a14 **)(data_ov002_022ce288 + 0x48c))->b0) return 0;
    if (b <= 4) {
        if (func_ov002_021c23ac(a, b + c) == 0) return 0;
        r = func_ov002_021c8940(a, b + c);
        if (r == 11 || r == 12 || r == 16) return 0x800;
    } else if (b == 11) {
        Ov002CardWord *row = data_ov002_022cf16c.players[a & 1].hand;
        if (func_ov002_021ca5bc(row[c].index * 2 + row[c].player) == 0) return 0;
        r = func_0202b878(row[c].id);
        switch (r) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
