#include "game/ov002_duel.h"
#include "ov002_core.h"

struct Hdr8a14 {
    u16 f0;
    u16 b0 : 1;
};

extern int Card_GetType(int id);
extern int func_ov002_021c23ac(int player, int index);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GoesToGrave(int x);

int func_ov002_021f8a14(u32 a, int b, int c) {
    int r;
    if (a != (*(struct Hdr8a14 **)(data_ov002_022ce288 + 0x48c))->b0) return 0;
    if (b <= 4) {
        if (func_ov002_021c23ac(a, b + c) == 0) return 0;
        r = Ov002_GetSlotType(a, b + c);
        if (r == 11 || r == 12 || r == 16) return 0x800;
    } else if (b == 11) {
        Ov002CardWord *row = data_ov002_022cf16c.players[a & 1].hand;
        if (Ov002_GoesToGrave(row[c].index * 2 + row[c].player) == 0) return 0;
        r = Card_GetType(row[c].id);
        switch (r) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
