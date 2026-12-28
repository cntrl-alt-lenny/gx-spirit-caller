#include "../game/ov002_ai.h"
#include "game/ov002_core.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

/* Use it when this monster can still attack and an opposing monster has 1000 to 1999 in the stat
 * of its battle position. */
int Ov002_AiUsesCard4919(Ov002Effect *effect) {
    int i;
    Ov002CardStats stats;
    int stat;

    if (Ov002_CanStillEnterBattlePhase(effect->player) != 0 && Ov002_CanAttack(effect->player,
            effect->slot, 1) != 0) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            int opponent = 1 - effect->player;
            if (SLOT(opponent, i).card.id != 0) {
                Ov002_ComputeCardStats(opponent, i, &stats);
                stat = SLOT(1 - effect->player, i).battlePosition != 0 ? stats.defense
                                                                       : stats.attack;
                if (stat >= 1000 && stat < 2000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
