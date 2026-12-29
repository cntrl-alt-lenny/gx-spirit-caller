/* Check activation conditions for summons and Fusion material recovery. */
#ifndef GAME_OV002_ACTIVATION_SUMMON_H_
#define GAME_OV002_ACTIVATION_SUMMON_H_

#include "ov002_effect.h"

int Ov002_CanActivateEnemyMainPhaseTrapMonster(Ov002Effect *effect, Ov002Effect *context);
/* The previous link is ignored but is passed to preserve the call sequence. */
int Ov002_CanActivateFusionFromList(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateFutureFusion(Ov002Effect *effect);
int Ov002_CanActivateLevelUpWithTurnMark(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivatePlayOrSummonWithSlotMark(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateRecoverFusionMaterial(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateReviveUnmarkedSelf(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSelfTributeOrMarkedRecovery(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateSummonFromBothGraves(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_CanActivateSummonFromDeckOrList(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSummonOneWithTwoNonMonsters(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSummonTrapMonster(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanActivateSummonWithDeckOrList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateSummonWithNamedAlly(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSummonWithNonemptyDeck(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateSummonWithSameIdInHand(Ov002Effect *self, Ov002Effect *arg);
int Ov002_CanActivateSummonWithZoneAndDeckOrList(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateTributeSelfToSpecialSummon(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanActivateWithDeckOrListEntry(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect, Ov002Effect *unusedContext);

#endif /* GAME_OV002_ACTIVATION_SUMMON_H_ */
