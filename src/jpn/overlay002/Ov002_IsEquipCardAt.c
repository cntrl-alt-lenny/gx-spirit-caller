#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern char data_ov002_022cf0cc[];
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
int Ov002_IsEquipCardAt(int player, int slot, int id) {
    if (id == 0) return 0;
    if (slot >= 5 && slot < FIELD_SLOT) {
        if (Card_IsMonster(id)) return 1;
    }
    if (Card_GetIcon(id) == 3) {
        if (slot <= 4) return 0;
        if (slot > FIELD_SLOT) return 1;
        return data_ov002_022cf08c.players[player & 1].slots[slot].active != 0;
    }
    switch (id) {
    case 0x1231: case 0x1238: case 0x13ea: case 0x1514:
    case 0x1980: case 0x1a18: case 0x1a69:
        if (slot >= 5 && slot < FIELD_SLOT) {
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
