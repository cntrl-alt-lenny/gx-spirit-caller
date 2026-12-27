#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern void Ov002_AiCacheBattleStats(int viewer);
extern int Ov002_AiSelectAttack(int player, int mode);

int Ov002_AiSimulateBattle(int player) {
    int totalDamage = 0;
    int i;

    AI_STATE.ownRemoved = 0;
    AI_STATE.otherRemoved = 0;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        SLOT(player, i).flags &= ~SLOT_ATTACK_USED;
        SLOT(player, i).flags &= ~SLOT_SECOND_ATTACK_USED;
        AI_STATE.attackScores[i] = 0;
    }
    if (Ov002_CanStillEnterBattlePhase(player)) {
        Ov002_AiCacheBattleStats(player);
        if (Ov002_AiSelectAttack(player, -1)) {
            Ov002Player *opponent = &DUEL.players[(1 - player) & 1];
            do {
                SLOT(player, AI_STATE.attackerSlot).flags |= 1 << ((SLOT(player,
                        AI_STATE.attackerSlot).flags >> 22 & 1) ? 23 : 22);
                if (AI_STATE.removeAttacker) {
                    SLOT(player, AI_STATE.attackerSlot).card.id = 0;
                    AI_STATE.ownRemoved++;
                }
                if (AI_STATE.removeTarget) {
                    opponent->slots[AI_STATE.targetSlot].card.id = 0;
                    AI_STATE.otherRemoved++;
                }
                AI_STATE.attackScores[AI_STATE.attackerSlot] = AI_STATE.damage + 1;
                totalDamage += AI_STATE.damage;
                Ov002_AiCacheBattleStats(player);
            } while (Ov002_AiSelectAttack(player, -1));
        }
    }
    return totalDamage;
}
