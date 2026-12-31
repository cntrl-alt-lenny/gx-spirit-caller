#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"

extern unsigned int Card_GetType(int id);

int Ov002_FilterManticoreOfDarknessCost(int player, int area, int index) {
    int r;
    if (player != gOv002_Chain.effect->player) {
        return 0;
    }
    if (area <= 4) {
        if (Ov002_CanSlotGoToGrave(player, area + index) == 0) {
            return 0;
        }
        r = Ov002_GetSlotType(player, area + index);
        if (r == 11 || r == 12 || r == 16) {
            return 0x800;
        }
    } else if (area == 11) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].hand;
        if (Ov002_GoesToGrave(row[index].index * 2 + row[index].player) == 0) {
            return 0;
        }
        r = Card_GetType(row[index].id);
        switch (r) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
