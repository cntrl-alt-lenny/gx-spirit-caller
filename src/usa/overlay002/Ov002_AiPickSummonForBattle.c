#include "../game/ov002_ai_state.h"

#include "game/ov002_core.h"
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_AiGetCardPositionPreference(int player, int id, int faceUp, int specialSummon);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern int Ov002_AiGetTributeCount(int player, int copy, int checkSet);
extern void Ov002_AiSaveMonsterRows(void *backup, int player);
extern void Ov002_AiRestoreMonsterRows(void *backup, int player);
extern void Ov002_AiSimulateAttackPositions(int player);
extern int Ov002_AiSimulateSummon(int player, int id, u16 position, int tributeCount,
        u16 *tributes);
extern int Ov002_AiSimulateBattle(int player);
extern int Ov002_AiGetPredictedBattleDamage(int player);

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
