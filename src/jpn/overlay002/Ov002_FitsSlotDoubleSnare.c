#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_target_slot.h"

int Ov002_FitsSlotDoubleSnare(Ov002Effect *effect, int player, int idx) {
    int id = Ov002_GetSlotCardId(player, idx);

    if (id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].faceUp == 0) {
        return 0;
    }
    if (Ov002_IsDoubleSnareTargetId(id) == 0) {
        return 0;
    }

    if (Card_IsMonster(id) != 0) {
        if (idx >= 5) {
            return 0;
        }
    } else {
        if (idx < 5) {
            return 0;
        }
    }

    if (Ov002_CanTargetSlot(effect, player, idx) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0) {
        return 0;
    }

    return Ov002_CanEffectDestroySlot(effect, player, idx, 1) != 0;
}
