#ifndef GAME_OV002_PREDICTION_H_
#define GAME_OV002_PREDICTION_H_

#include "ov002_ai.h"

enum { AI_DIRECT_TARGET = MONSTER_SLOTS, AI_SIMULATE = -1 };
enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

/* The prediction copied to AI_STATE.direct and the seven words after it. */
typedef struct {
    int direct;
    int acceptable;
    int attackerSlot;
    int targetSlot;
    int removeAttacker;
    int removeTarget;
    int damageTaken;
    int damageDealt;
} Ov002AttackPrediction;

extern Ov002AttackPrediction gOv002_AiState_AttackPrediction;
#define AI_ATTACK gOv002_AiState_AttackPrediction

/* Interior labels for one stat in each 11-word monster entry. */
typedef struct {
    int value;
    int skip[AI_STAT_WORDS - 1];
} Ov002CachedStat;

extern Ov002CachedStat gOv002_AiCachedFlags[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedLevels[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedAttacks[][MONSTER_SLOTS];
extern Ov002CachedStat gOv002_AiCachedDefences[][MONSTER_SLOTS];
#define CACHED_LEVEL(p, s) (gOv002_AiCachedLevels[p][s].value)
#define CACHED_ATTACK(p, s) (gOv002_AiCachedAttacks[p][s].value)
#define CACHED_DEFENCE(p, s) (gOv002_AiCachedDefences[p][s].value)

/* Some lookups start at the workspace base, five words before the stats. */
typedef struct {
    int skip[10];
    int value;
} Ov002WorkspaceAttack;

#define AI_ROW_BYTES (MONSTER_SLOTS * AI_STAT_WORDS * 4)
#define AI_ROW(p) ((char *)&AI_STATE + (p) * AI_ROW_BYTES)
#define AI_CACHED(row, s, stat) \
    (*(int *)((row) + (s) * (AI_STAT_WORDS * 4) + (0x14 + 4 * (stat))))

typedef Ov002Slot Ov002MonsterRow[MONSTER_SLOTS];

int Ov002_AiAtRiskOfLethalAttack(int player);
void Ov002_AiCacheBattleStats(int viewer);
int Ov002_AiChooseAttackTarget(int player, int attackerSlot, int checkCost, int mandatory);
int Ov002_AiChooseAttacker(int player, int mandatory);
int Ov002_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition);
int Ov002_AiChooseSlotPosition(int player, int slot);
int Ov002_AiChooseSummonPosition(
        int player, int cardId, int faceUp, int tributeCount, u16 *tributes, int specialSummon);
int Ov002_AiCompareBoards(int player);
void Ov002_AiEstimateCardStats(int player, int slot, int *stats);
int Ov002_AiEvaluateAttackTargets(
        int player, int attacker, int checkCost, Ov002AttackPrediction *out, int mandatory);
int Ov002_AiFindStrongestMonster(
        int viewer, int player, int exclude, int useAttack, int useDefence);
int Ov002_AiFindWeakestMonster(int viewer, int player, int exclude, int useAttack, int useDefence);
int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack, int useDefence);
int Ov002_AiGetCardPositionPreference(int player, int id, int faceUp, int specialSummon);
void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);
int Ov002_AiGetHighestCachedAttackExcept(int player, int exclude, int checkRestrictions);
int Ov002_AiGetHighestPositionStat(int player);
void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
int Ov002_AiGetPredictedBattleDamage(int player);
int Ov002_AiHasEquipTargetWithAtLeast1300Attack(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiIsBattleResistantMonster(int cardId);
int Ov002_AiIsMultipleAttackMonster(int cardId);
int Ov002_AiIsRiskyBattleTarget(int id);
int Ov002_AiPickHandCardByStats(
        int player, Ov002AiFilter filter, int attackOrder, int defenceOrder);
int Ov002_AiPickMaskedMonsterByStats(
        int player, unsigned int mask, int attackOrder, int defenceOrder);
int Ov002_AiPickStrongestByPosition(int player, unsigned int mask, int position);
int Ov002_AiPickSummonForBattle(int player, int tributeFilter);
void Ov002_AiPredictAttack(
        int player, int source, int target, int mandatory, Ov002AttackPrediction *out);
void Ov002_AiPredictSummonedStats(int player, int id, int tributeCount, u16 *tributes, int *stats);
void Ov002_AiRestoreMonsterRows(void *backup, int unusedPlayer);
int Ov002_AiRunBattlePhase(void);
int Ov002_AiRunBattlePreparation(void);
int Ov002_AiRunLateSummonsAndPositions(void);
int Ov002_AiRunMainAndBattleStep(void);
int Ov002_AiRunPreBattleSummons(void);
void Ov002_AiSaveMonsterRows(void *backup, int unusedPlayer);
int Ov002_AiScoreAttackAgainst2000(int player, int slotIndex);
int Ov002_AiScoreByBaseAttack(int player, int slotIndex);
int Ov002_AiScoreDefenseMinusAttack(int player, int slotIndex);
int Ov002_AiScoreLowAttackSlot(int player, int slotIndex);
int Ov002_AiSelectAttack(int player, int mode);
int Ov002_AiShouldAttemptAttack(int player, int attacker, int target, int checkCost);
int Ov002_AiShouldClearBothMonsterRows(Ov002Effect *effect);
void Ov002_AiSimulateAttackPositions(int player);
int Ov002_AiSimulateBattle(int player);
int Ov002_AiSumMonsterAttack(int viewer, int player);
int Ov002_AiTestAttackDeclarationReply(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiTestDamageStepReply(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiTryBattleCards(int player, int willAttack);
int Ov002_AiTryChangePosition(int player, int slot, int ignoreAttackScores);
int Ov002_AiWeighBattlePosition(int player, int attack, int defense);

#endif /* GAME_OV002_PREDICTION_H_ */
