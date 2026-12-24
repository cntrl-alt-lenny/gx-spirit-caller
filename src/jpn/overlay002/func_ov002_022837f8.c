#include "../game/ov002_duel.h"

struct Stat { int value; char pad[40]; };

extern struct Stat data_ov002_022cd468[][5];
extern struct Stat data_ov002_022cd470[][5];
extern struct Stat data_ov002_022cd464[][5];
extern int Ov002_GetSlotCardId(int player, int slot);
int func_ov002_022837f8(int player, int source, int target) {
    int result;
    switch (Ov002_GetSlotCardId(player, source)) {
    case 0x1524: case 0x15e0: case 0x17d7: case 0x17d8: case 0x1823: case 0x1829:
        result = 0;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].active != 0) return result;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].value != 0) result = 1;
        return result;
    case 0x17df:
        result = 0;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].active == 0) return result;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].value != 0) result = 1;
        return result;
    case 0x1963:
        result = 0;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].active == 0) return result;
        if (data_ov002_022cd468[1-player][target].value <= 3) result = 1;
        return result;
    case 0x1752:
        result = 0;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].value == 0) return result;
        if (data_ov002_022cd470[1-player][target].value >= 0x7d0) result = 1;
        return result;
    case 0x18f3:
        return data_ov002_022cf08c.players[(1-player)&1].slots[target].value;
    case 0x19c2:
        result = 0;
        if (data_ov002_022cf08c.players[(1-player)&1].slots[target].active == 0) return result;
        if ((data_ov002_022cd464[1-player][target].value & data_ov002_022cf08c.players[player&1].slots[source].counter) != 0) result = 1;
        return result;
    }
    return 0;
}
