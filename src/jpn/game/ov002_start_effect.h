/* Start card effects by choosing costs, targets and options. */
#ifndef GAME_OV002_START_EFFECT_H_
#define GAME_OV002_START_EFFECT_H_

#include "ov002_effect.h"

int Ov002_StartAddPlayerEffectForCopy(Ov002Effect *effect);
int Ov002_StartCheckSourceAndQueueActivation(Ov002Effect *effect);
int Ov002_StartChooseAndDiscardHandCard(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartChooseAndSendHandCard(Ov002Effect *effect);
int Ov002_StartChooseEffectAndPayCost(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartChooseOneTribute(Ov002Effect *effect);
int Ov002_StartChooseTwoOrThreeTributes(Ov002Effect *effect);
int Ov002_StartDiscardCost(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartOfferEffectAndApplyCost(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOfferEffectModesAndActivate(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOptionalAfterCardChecks(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOptionalExtraAttack(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOptionalLevelUp(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOptionalSpecialSummon(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartOptionalSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartPitchBlackPowerStone(Ov002Effect *self, Ov002Effect *previous);
int Ov002_StartRemoveChosenGraveCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartSelectAndSendSlot(Ov002Effect *effect);
int Ov002_StartSelectAndTributeMonster(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartSendHandCost(Ov002Effect *effect);
int Ov002_StartSkullLair(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_StartTributeSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_StartTributeSelfOrClearEffect(Ov002Effect *effect);
int Ov002_StartTypeZeroMagicCrusher(Ov002Effect *self, Ov002Effect *arg);

#endif /* GAME_OV002_START_EFFECT_H_ */
