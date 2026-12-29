/* Test whether a card can be activated in the current duel. */
#ifndef GAME_OV002_ACTIVATION_H_
#define GAME_OV002_ACTIVATION_H_

#include "ov002_effect.h"

int Ov002_CanActivateAgainstFaceDownDefender(void);
int Ov002_CanActivateAgainstFaceUpDefender(void);
int Ov002_CanActivateAppropriate(Ov002Effect *effect);
int Ov002_CanActivateAstralBarrier(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateCaptureMonster(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateDefenceBattleEvent(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg);
int Ov002_CanActivateDiscardSpellOrPlay(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_CanActivateDrawUnlessOpponentBlocks(Ov002Effect *effect);
int Ov002_CanActivateDrawWithHandCost(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateEnemyOwnedMonsterToGrave(Ov002Effect *effect);
int Ov002_CanActivateEquipFromList(Ov002Effect *effect);
int Ov002_CanActivateExtraAttack(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other);
int Ov002_CanActivateMonsterToGraveByBattle(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOnAttackOfFaceUpDefender(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOrdealOfATraveler(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivatePitchBlackPowerStone(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateRedirectAttackOnOwnMonster(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateRedirectAttackOrEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateRemoveFromOpposingGrave(Ov002Effect *effect);
int Ov002_CanActivateRemoveFromOwnGrave(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateRemoveMonstersByLevel(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateRoyalOppression(Ov002Effect *a, Ov002Effect *b);
int Ov002_CanActivateSendFaceUpUmi(Ov002Effect *effect);
int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);
int Ov002_CanActivateSoulDemolition(Ov002Effect *self);
int Ov002_CanActivateSpellTrapResponse(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateSpendOwnSpellCounters(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateTheDragonsBead(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateToonDefense(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateTurnMonsterFaceDown(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateUltimateOffering(Ov002Effect *effect);
int Ov002_CanActivateWithAnyMonsterInHand(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithCardsInOpposingDeck(Ov002Effect *effect);
int Ov002_CanActivateWithCardsInOpposingHand(Ov002Effect *effect);
int Ov002_CanActivateWithCardsInOwnDeck(Ov002Effect *effect);
int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateWithEmptyHand(Ov002Effect *effect);
int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self);
int Ov002_CanActivateWithFiveListableCards(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_CanActivateWithHandSendCost(Ov002Effect *effect);
int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithOtherHandCard(Ov002Effect *effect);
int Ov002_CanActivateWithSourceSlotEffect(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithTargetsOnBothSides(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithTributableMonster(Ov002Effect *effect);
int Ov002_CanActivateWithTwoListableCards(Ov002Effect *effect);
int Ov002_CanActivateWithoutSlotCheck(void);

#endif /* GAME_OV002_ACTIVATION_H_ */
