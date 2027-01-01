#include "game/ov002_battle.h"
#include "game/ov002_effect.h"
#include "game/ov002_player_fields.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_duel.h"
typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_CanActivateBattleAgainstStoredType(Ov002Effect *self) {
    int val = (int)gOv002_Duel.players[self->player & 1].slots[self->slot].counter;
    u32 bit = self->player;
    u32 idx = self->slot;
    int r;

    if (self->event != EVENT_CALCULATE_DAMAGE) {
        return 1;
    }
    if (gOv002_Battle.player == bit && gOv002_Battle.slot == idx) {
        r = Ov002_GetSlotType(gOv002_Battle.other, gOv002_Battle.otherSlot);
        if (r != 0 && r == val) {
            return 1;
        }
        return 0;
    }
    if (gOv002_Battle.other == bit && gOv002_Battle.otherSlot == idx) {
        r = Ov002_GetSlotType(gOv002_Battle.player, gOv002_Battle.slot);
        if (r != 0 && r == val) {
            return 1;
        }
        return 0;
    }
    return 0;
}
