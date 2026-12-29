#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesControlEquip(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int i;
    int excluded2, excluded1, minimum;

    if (Ov002_AiAtRiskOfLethalAttack(effect->player) != 0) {
        return 1;
    }
    excluded2 = SPIRIT_REAPER;
    excluded1 = GEARFRIED_THE_IRON_KNIGHT;
    minimum = 1800;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (Ov002_EffectFitsSlot(effect, 1 - effect->player, i) != 0 &&
                Ov002_IsSlotUnaffectedByEffect(effect, 1 - effect->player, i) == 0 &&
                Ov002_CanChangeControl(1 - effect->player, i, effect->id) != 0) {
            int id = Ov002_GetSlotCardId(1 - effect->player, i);
            switch (id) {
            case GEARFRIED_THE_IRON_KNIGHT:
            case SPIRIT_REAPER:
                continue;
            }
            if (Ov002_GetSlotAttack(1 - effect->player, i) >= minimum) {
                return 1;
            }
        }
    }
    return 0;
}
