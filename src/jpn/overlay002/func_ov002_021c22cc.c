#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsToken(int id);
int Ov002_CanSlotGoToGrave(int player, int index) {
    int id = Ov002_GetSlotCardId(player, index);
    u32 flags;
    if (!id) {
        return 0;
    }
    if (id == DARK_MAGICIAN_OF_CHAOS) {
        u32 bits = gOv002_Duel.players[player & 1].slots[index].flags;
        u32 h = gOv002_Duel.players[player & 1].slots[index].active;
        if ((h & ~((bits >> 6) & 1)) & ~(((bits >> 1) | (bits >> 2)) & 1)) {
            return 0;
        }
    }
    if (Card_IsToken(id)) {
        return 0;
    }
    flags = Ov002_GetRemoveInsteadMask();
    if (flags & 1) {
        return 0;
    }
    if (flags & 2) {
        if (Card_IsMonster(id)) {
            return 0;
        }
    }
    if (flags & 4) {
        if (!gOv002_Duel.players[player & 1].slots[index].card.player) {
            return 0;
        }
    }
    if (flags & 8) {
        if (gOv002_Duel.players[player & 1].slots[index].card.player == 1) {
            return 0;
        }
    }
    return 1;
}
