#ifndef GAME_OV002_AI_H_
#define GAME_OV002_AI_H_

#include "ov002_ai_state.h"
#include "ov002_core.h"
#include "ov002_chain.h"

/* Each half of a target mask covers one player's field. */
enum { AI_MASK_SHIFT = 16, AI_MAIN_TWO_STEP = 7 };
enum { AI_BEHIND = -2, AI_AHEAD = 2, AI_EVEN = 0, AI_FACING_2000_ATK = -4 };
enum {
    AI_STAT_LEVEL = 4, AI_STAT_ATTACK = 5, AI_STAT_DEFENCE = 6,
    AI_STAT_BASE_ATTACK = 7, AI_STAT_WORDS = 11
};
enum { AI_ATTACK_POSITION = 0, AI_DEFENCE_POSITION = 1, AI_UNDECIDED = -1 };
enum { AI_TARGET_ACTION = 11 };

typedef int (*Ov002AiScore)(int player, int slot);

typedef struct {
    u32 cardId;
    int (*test)(Ov002Effect *effect, Ov002Effect *previous);
} Ov002AiRule;                  /* 8 bytes, checked in table order */

int Ov002_AiAcceptAnyCostDownDiscard(int player, int area, int index);
int Ov002_AiAcceptAnyHandCard(int player, int area, int index);
int Ov002_AiAcceptHandSpell(int player, int area, int index);
int Ov002_AiAcceptsEquipOnStrongMonster(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiAlwaysAcceptCard(void);
int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiCanPickTributes(int player, int copy, int mode);
int Ov002_AiCanReplaceDifferentFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon);
int Ov002_AiChooseAttributes(int player, int effectId, int options);
int Ov002_AiChooseDeckCardKind(unsigned int player);
int Ov002_AiChooseDeclaredCardId(int player, int id);
int Ov002_AiChooseMonsterType(int player, int cardId);
int Ov002_AiChooseRandomFittingTarget(Ov002Effect *effect, int player);
int Ov002_AiGetElementalHeroIndex(int cardId);
int Ov002_AiGuessHandCardKind(int player, int handIndex);
int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiHasNoFittingOwnSlot(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiHasNoOwnFaceUpFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiHasSpellDiscardCandidate(int player);
int Ov002_AiHasUsableBackRowCopy(int player, int targetId);
int Ov002_AiIsBehindOrHasPriorityTarget(Ov002Effect *effect);
int Ov002_AiIsCreatureSwapCandidate(int cardId);
int Ov002_AiLacksMatchingPlayerEffect(Ov002Effect *effect);
int Ov002_AiPassesSetDuplicateCheck(int player, int id);
void Ov002_AiPickFilteredEffectTarget(int player, int effectId, Ov002SlotTest filter);
int Ov002_AiPickHandCardByScore(int player, Ov002AiFilter filter, Ov002AiScore score);
int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
int Ov002_AiPredictRemovalByEffect(int player, int source, int target);
int Ov002_AiPrefersDefenceWhenFaceDown(int id);
int Ov002_AiPrefersMonsterForSummonOrSet(int player, int card);
int Ov002_AiRateLifeGain(int player);
int Ov002_AiRunClosingPlays(void);
int Ov002_AiRunOpeningPlays(void);
int Ov002_AiRunSummonOrSetStep(void);
int Ov002_AiShouldActivateFieldEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiShouldFlipBeforeTribute(int player, int slotIndex);
int Ov002_AiShouldGainLife(Ov002Effect *effect);
int Ov002_AiShouldKeepCard(int player, int priority, int id);
int Ov002_AiShouldSetBackRow(int player, int checkHand);
/* A nonzero result tells the computer to skip this activation. */
int Ov002_AiShouldSkipActivation(Ov002Effect *effect);
int Ov002_AiShouldUseHandCard(int player);
int Ov002_AiSimulateSummon(int player, int id, u16 position, int tributeCount, u16 *tributes);
int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster);
int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule);
int Ov002_AiTryEffectsAndFlips(int player);
int Ov002_AiTryMainPhaseOneCards(int player);
int Ov002_AiTryPriorityNormalSummon(int player);
int Ov002_AiTrySetSpellOrTrap(int player);
int Ov002_AiTrySpecialSummon(int player, int allowTributes);
int Ov002_AiUsesCathedralOfNobles(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_AiUsesControlEquip(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_AiUsesMagicalBlast(Ov002Effect *effect, int unused);
int Ov002_AiUsesMassSummonFromRemoved(Ov002Effect *effect, Ov002Effect *unusedPrevious);

extern Ov002CardStats gOv002_AiState_BattleStats[2][MONSTER_SLOTS];

#endif /* GAME_OV002_AI_H_ */
