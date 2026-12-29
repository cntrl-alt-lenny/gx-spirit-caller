/* Resolve card effects that change the duel or its active effects. */
#ifndef GAME_OV002_RESOLVE_H_
#define GAME_OV002_RESOLVE_H_

#include "ov002_effect.h"

int Ov002_ResolveAddOneSelfCounter(Ov002Effect *effect);
int Ov002_ResolveAddTargetCounterByEffect(Ov002Effect *effect);
int Ov002_ResolveApplyEffectToOpponent(Ov002Effect *effect);
int Ov002_ResolveApplyEffectToSelf(Ov002Effect *effect);
int Ov002_ResolveApplyKindThreeToTarget(Ov002Effect *effect);
int Ov002_ResolveApplyKindTwoToFittingSlots(Ov002Effect *effect);
int Ov002_ResolveApplyKindTwoToTarget(Ov002Effect *effect);
int Ov002_ResolveApplyOpponentEffectWithValue(Ov002Effect *effect);
int Ov002_ResolveApplyOpposingPlayerEffectByTurn(Ov002Effect *effect);
int Ov002_ResolveApplyOwnPlayerEffectByTurn(Ov002Effect *p, Ov002Effect *unused1);
int Ov002_ResolveApplyPlayerEffect(Ov002Effect *effect);
int Ov002_ResolveApplyPlayerZeroEffect(Ov002Effect *effect);
int Ov002_ResolveApplySelfBattleEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveApplySelfSlotEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveBlockSelectedZones(Ov002Effect *effect);
int Ov002_ResolveChangeFittingTargetPosition(Ov002Effect *effect);
int Ov002_ResolveChangeTargetControl(Ov002Effect *effect);
int Ov002_ResolveDestinyBoard(Ov002Effect *effect);
int Ov002_ResolveDifferentDimensionGate(Ov002Effect *effect);
int Ov002_ResolveDimensionhole(Ov002Effect *effect);
int Ov002_ResolveFairyBox(Ov002Effect *effect);
int Ov002_ResolveFieldSpellAndLifeChanges(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveGain3000OrLose5000OrBoth(Ov002Effect *effect);
int Ov002_ResolveGrantSelfExtraAttack(Ov002Effect *effect);
int Ov002_ResolveLastWill(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveLinkSelfToBattleSlot(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveLinkTargetToActiveMonster(Ov002Effect *effect);
int Ov002_ResolveMarkFittingMonsterSlots(Ov002Effect *effect);
int Ov002_ResolveNegateAndMarkSpellOrTrap(Ov002Effect *unusedEffect, Ov002Effect *previous);
int Ov002_ResolveOrdealOfATraveler(Ov002Effect *effect);
int Ov002_ResolveParasiteParacide(Ov002Effect *self);
int Ov002_ResolvePitchBlackPowerStone(Ov002Effect *effect);
int Ov002_ResolvePrepareToStrikeBack(Ov002Effect *effect, Ov002Effect *context);
int Ov002_ResolveRedirectAttackToFittingTarget(Ov002Effect *effect);
int Ov002_ResolveRedirectAttackToStoredTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRedirectEffectTarget(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveReplaceFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRoyalOppression(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSetTargetFaceDownDefence(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveSkullLair(Ov002Effect *effect);
int Ov002_ResolveSwitchFittingPositions(Ov002Effect *effect);
int Ov002_ResolveSwitchTargetByPosition(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveTheUnhappyMaiden(Ov002Effect *self);
int Ov002_ResolveTypeZeroMagicCrusher(Ov002Effect *effect);

#endif /* GAME_OV002_RESOLVE_H_ */
