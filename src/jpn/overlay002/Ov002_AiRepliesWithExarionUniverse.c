#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_AiRepliesWithExarionUniverse(void) {
    int stats[AI_STAT_WORDS];
    int attack;

    Ov002_AiGetMonsterStats(BATTLE.other, BATTLE.otherSlot, stats);
    attack = Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
    return (attack - 400) > stats[AI_STAT_DEFENCE];
}
