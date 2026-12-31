#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotGearfriedTheIronKnight(Ov002Effect *effect, int player, int idx) {
    int loc;
    int result;
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (idx < 5) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, idx, 0) == 0) {
        return 0;
    }
    loc = (u16)effect->value;
    if (player != (loc & 0xff)) {
        return 0;
    }
    if (idx != ((loc >> 8) & 0xff)) {
        return 0;
    }
    result = Ov002_FindSlotByCopy(effect->copy);
    if (result < 0) {
        return 0;
    }
    return Ov002_HasAttachmentFromSlot(player, idx, result & 0xff, ((unsigned short)result >> 8) & 0xff) != 0;
}
