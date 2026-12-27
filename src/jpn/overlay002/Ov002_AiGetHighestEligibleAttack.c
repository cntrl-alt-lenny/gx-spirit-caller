#include "../game/ov002_ai.h"

extern int func_ov002_021be2a4(int player, int slot, int one);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int mode);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);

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
            eligible = func_ov002_021be2a4(player, slot, 1);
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
