#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_prediction.h"

int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode) {
    int slot;
    int bestAttack = -1;
    Ov002Slot *cursor = DUEL.players[player & 1].slots;
    int stats[AI_STAT_WORDS];

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor++) {
        int id;
        int eligible;
        if (slot == skipSlot) {
            continue;
        }
        id = cursor->card.id;
        if (id == 0) {
            continue;
        }
        if (mode != 0) {
            eligible = Ov002_CanAttack(player, slot, 1);
        } else {
            eligible = Ov002_PassesAttackRestrictions(player, slot, 1);
        }
        if (eligible == 0) {
            continue;
        }
        Ov002_AiGetMonsterStats(player, slot, stats);
        {
            int attack = stats[AI_STAT_ATTACK];
            if (attack > bestAttack) {
                bestAttack = attack;
            }
        }
    }
    return bestAttack;
}
