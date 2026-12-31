#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);

int Ov002_FitsSlotSpellPurification(Ov002Effect *unusedEffect, int player, int idx) {
    unsigned int id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0) {
            return 0;
        }
    }
    if (Card_GetType(id) != 0x16) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (Card_GetIcon(id) != 4) {
        return 0;
    }
    return ((gOv002_Duel.players[player & 1].slots[idx].flags >> 9) & 1) == 0;
}
