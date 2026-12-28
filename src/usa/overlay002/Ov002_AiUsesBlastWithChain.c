#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_AiUsesBlastWithChain(Ov002Effect *effect) {
    int slot;

    if (!Ov002_CountFieldCardsIncludingBattle(1 - effect->player)) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, GEARFRIED_THE_IRON_KNIGHT, -1)) {
        return 1;
    }
    slot = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);
    if (slot >= 0) {
        if (Ov002_GetSlotAttack(effect->player, slot) >= 1800) {
            return 1;
        }
    }
    return 0;
}
