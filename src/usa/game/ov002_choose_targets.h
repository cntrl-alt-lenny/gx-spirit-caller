/* Choose and record the targets of a card effect. */
#ifndef GAME_OV002_CHOOSE_TARGETS_H_
#define GAME_OV002_CHOOSE_TARGETS_H_

#include "ov002_effect.h"

int Ov002_ChooseAttackTarget(int player);
int Ov002_ChooseAttacker(int player);
int Ov002_ChooseAttackingSlot(Ov002Effect *effect);
int Ov002_ChooseAttribute(Ov002Effect *effect);
int Ov002_ChooseDeclaredCardName(Ov002Effect *effect);
int Ov002_ChooseDistinctFieldTargets(Ov002Effect *effect);
int Ov002_ChooseEquipTarget(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseFieldTargetForOptionTwo(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseGraveRecoveryWithPolymerization(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseGraveRemovalTargets(Ov002Effect *effect);
int Ov002_ChooseGraveTargetsForBothPlayers(Ov002Effect *effect);
int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ChooseMultipleListTargets(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseOpponent(Ov002Effect *effect);
int Ov002_ChoosePitchBlackPowerStone(Ov002Effect *p, Ov002Effect *x);
int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, Ov002Effect *context);
int Ov002_ChooseReplacementEffectTarget(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ChooseSoulDemolition(Ov002Effect *effect);
int Ov002_ChooseStoreDefenderCopy(Ov002Effect *effect);
s32 Ov002_FitsAdjacentFreeMonsterZone(Ov002Effect *obj, s32 a, s32 b);
int Ov002_FitsAlternateMonsterTarget(Ov002Effect *effect, int b, int c);
int Ov002_FitsAlternateSpellOrTrap(Ov002Effect *effect, int player, int slot);
int Ov002_FitsDarkMagicianTribute(Ov002Effect *effect, int player, int slot);
int Ov002_FitsFreeZoneExceptLast(Ov002Effect *effect, int player, int slot);
int Ov002_FitsNewEquipTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsOpponentThenOwnSlot(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSameSideAlternateMonster(Ov002Effect *effect, int b, int c);
int Ov002_FitsTwoOpposingThenOwn(Ov002Effect *effect, int player, int slot);
int Ov002_FitsTwoOwnThenOpponent(Ov002Effect *effect, int player, int slot);
int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);
int Ov002_FitsUnusedOpponentMonsterZone(Ov002Effect *effect, int player, int slot);
int Ov002_FitsUnusedOpponentSpellZone(Ov002Effect *effect, int player, int slot);
int Ov002_FitsZoneBesideFirstTarget(Ov002Effect *effect, int player, int slot);
int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);
void Ov002_StoreFieldTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int slot);
void Ov002_StoreListTargetCopy(
        Ov002Effect *effect, unsigned int side, unsigned int area, unsigned int copy);
int Ov002_TargetsOneMonsterSlot(Ov002Effect *effect);
/* A lone Trap Monster in a monster slot also qualifies. */
int Ov002_TargetsOneSpellOrTrap(Ov002Effect *effect);
int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);

#endif /* GAME_OV002_CHOOSE_TARGETS_H_ */
