#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);

int Ov002_FitsSlotDestroyFaceUpSpell(Ov002Effect *effect, int player, int idx) {
    unsigned int id = gOv002_Duel.players[player & 1].slots[idx].card.id;
    if (id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (idx < 5 || idx > 10) {
        return 0;
    }
    if (((gOv002_Duel.players[player & 1].slots[idx].flags >> 9) & 1) == 0) {
        if (Card_GetType(id) == 0x17) {
            return 0;
        }
    }
    if (Ov002_CanEffectDestroySlot(effect, player, idx, 0) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
