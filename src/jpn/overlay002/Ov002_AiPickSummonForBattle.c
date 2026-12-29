#include "../game/ov002_ai_state.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_summon_rules.h"

#include "../game/ov002_core.h"

/* Filter 1 requires tributes, 0 excludes them, and -1 tries either. */
int Ov002_AiPickSummonForBattle(int player, int tributeFilter) {
    int id;
    Ov002Slot backup[2][MONSTER_SLOTS];
    int attacked;
    Ov002CardStats stats;
    int handIndex;
    int bestIndex = -1;
    int bestDamage = Ov002_AiGetPredictedBattleDamage(player);
    u32 bestLosses = AI_STATE.otherRemoved;
    int slot;
    int tributeCount;
    int damage;
    int better;
    int chosen;

    for (handIndex = 0; handIndex < DUEL.players[player & 1].handCount; handIndex++) {
        u16 tributes[4];
        int packed;
        id = DUEL.players[player & 1].hand[handIndex].id;
        if (!(Ov002_GetNormalSummonOrSetMask(player, COPY(DUEL.players[player &
                1].hand[handIndex])) & 0x10)) {
            continue;
        }
        if (Ov002_AiShouldKeepCard(player, 2, (u16)id) != 0) {
            continue;
        }
        if (Ov002_AiGetCardPositionPreference(player, id, 0, 0) == 1) {
            continue;
        }
        tributeCount = Ov002_AiGetTributeCount(player, COPY(DUEL.players[player &
                1].hand[handIndex]), 0);
        int valid = 1;
        if (tributeFilter == (tributeCount == 0)) {
            continue;
        }
        chosen = 0;
        while (chosen < tributeCount) {
            packed = Ov002_AiPickNextTribute(player, id, 0, chosen, tributes);
            if (packed < 0) {
                valid = 0;
                break;
            }
            /* A card that counts as two tributes is entered twice. */
            if (Ov002_CountsAsTwoTributes(player, id, (u8)packed, (u8)((u16)packed >> 8)) != 0) {
                tributes[chosen++] = packed;
            }
            tributes[chosen++] = packed;
        }
        if (!valid) {
            continue;
        }
        better = 0;
        Ov002_AiSaveMonsterRows(backup, player);
        Ov002_AiSimulateAttackPositions(player);
        slot = Ov002_AiSimulateSummon(player, id, 0, tributeCount, tributes);
        if (slot >= 0) {
            Ov002_ComputeCardStats(player, slot, &stats);
        }
        damage = Ov002_AiSimulateBattle(player);
        AI_STATE.ownRemaining = Ov002_CountMonsters(player);
        AI_STATE.otherRemaining = Ov002_CountMonsters(1 - player);
        attacked = DUEL.players[player & 1].slots[slot].flags >> 22 & 1;
        Ov002_AiRestoreMonsterRows(backup, player);
        if (slot >= 0 && stats.attack >= 900 && attacked != 0) {
            if (bestDamage < damage) {
                better = 1;
            }
            if (damage == bestDamage && bestLosses < AI_STATE.otherRemoved) {
                if (AI_STATE.ownRemaining != 0) {
                    better = 1;
                }
            }
            if (better) {
                bestLosses = AI_STATE.otherRemoved;
                bestDamage = damage;
                bestIndex = handIndex;
            }
        }
    }
    return bestIndex;
}
