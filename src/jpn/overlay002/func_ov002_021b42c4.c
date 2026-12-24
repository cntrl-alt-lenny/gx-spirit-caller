#include "../game/ov002_duel.h"

struct Input { u16 index:16; u16 kind:4; u16 rest:12; };

extern int Ov002_GetSlotCardId(int a, int b);
int func_ov002_021b42c4(struct Input *p, int arg1, int arg2) {
    int index = p->index;
    int a = index & 0xff;
    int b = (index >> 8) & 0xff;
    switch (p->kind) {
    case 10: case 11: case 12: case 13:
        if (data_ov002_022cf08c.players[a & 1].slots[b].card.id != 0)
            return 1;
        break;
    case 6: case 7: case 8: case 9:
        switch (Ov002_GetSlotCardId(a, b)) {
        case 0x1103: case 0x137d: case 0x17b7: case 0x180f:
        case 0x1a36: case 0x1a7e: case 0x1a9b: case 0x1a9c:
            if (!((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 6) & 1))
                return arg1;
            break;
        case 0x1602:
            return arg1 && arg2;
        case 0x19ed:
            return 2;
        case 0x1243: case 0x13f0: case 0x14b2: case 0x14fc:
        case 0x16a2: case 0x184b: case 0x18d3: case 0x1b65:
            if (!((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 6) & 1))
                return 1;
            break;
        }
        break;
    }
    return 0;
}
