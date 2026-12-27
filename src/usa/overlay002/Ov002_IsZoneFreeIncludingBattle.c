#include "../game/ov002_duel.h"

extern int gOv002_Battle[];

extern int Ov002_IsZoneUsable(int side, int slot);

int Ov002_IsZoneFreeIncludingBattle(int side, int idx) {
    Ov002CardWord *s = &data_ov002_022cf08c.players[side & 1].slots[idx].card;
    if (s->id) return 0;
    if (data_ov002_022cf08c.flags & 1) {
        if (side == gOv002_Battle[0] && idx == gOv002_Battle[7]) {
            if (((Ov002CardWord *)((char *)gOv002_Battle + 0xc4))->id) return 0;
        }
        if (side == gOv002_Battle[1] && idx == gOv002_Battle[8]) {
            if (((Ov002CardWord *)((char *)gOv002_Battle + 0xd8))->id) return 0;
        }
    }
    return Ov002_IsZoneUsable(side, idx) != 0;
}
