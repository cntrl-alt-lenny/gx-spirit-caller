/* Resolve effects that summon, revive or equip monsters. */
#ifndef GAME_OV002_RESOLVE_SUMMON_H_
#define GAME_OV002_RESOLVE_SUMMON_H_

#include "ov002_effect.h"

int Ov002_ResolveDelayedFusionFromDeck(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveEquipGraveMonsterWithCaptureLink(Ov002Effect *effect);
int Ov002_ResolveEquipSelfOrChangeLifePoints(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveEquipTarget(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_ResolveFusionSummon(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect);
int Ov002_ResolveReviveBothOnOffFieldTrigger(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveReviveCompleteMaterialGroup(Ov002Effect *effect);
int Ov002_ResolveReviveEligibleGroupMembers(Ov002Effect *effect, Ov002Effect *context);
int Ov002_ResolveReviveForBothPlayers(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveReviveOrSendChosenDeckKind(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSummonCopiesAfterLifeChange(Ov002Effect *effect);
int Ov002_ResolveSummonDeckChoiceByPosition(Ov002Effect *effect);
int Ov002_ResolveSummonFilteredDeckChoice(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveSummonFusionChoice(Ov002Effect *effect);
int Ov002_ResolveSummonFusionWithEffectId(Ov002Effect *effect);
int Ov002_ResolveSummonMoreCopiesFromDeck(Ov002Effect *effect);
int Ov002_ResolveSummonMultipleListChoices(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSummonOrBranchByStoredType(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveSummonRemovedTarget(Ov002Effect *effect);
int Ov002_ResolveSummonSingleToken(Ov002Effect *effect);
int Ov002_ResolveSummonTokens(Ov002Effect *effect);
/* Without a free monster zone, request destruction of the back-row card instead. */
int Ov002_ResolveUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *unusedPrevious);

#endif /* GAME_OV002_RESOLVE_SUMMON_H_ */
