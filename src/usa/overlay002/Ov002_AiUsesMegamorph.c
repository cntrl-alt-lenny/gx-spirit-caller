#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_AiUsesMegamorph(Ov002Effect *effect) {
    int targetSlot;
    unsigned int player = effect->player;

    if (DUEL.players[player & 1].lifePoints < DUEL.players[(1 - player) & 1].lifePoints) {
        targetSlot = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);
        if (Ov002_CountSlotLinksById(effect->player, targetSlot, MEGAMORPH)) {
            targetSlot = Ov002_AiPickEquipTarget(effect, effect->player, targetSlot, 0);
        }
        if (targetSlot >= 0) {
            if (Ov002_GetSlotAttack(effect->player, targetSlot) >= 1500) {
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}
