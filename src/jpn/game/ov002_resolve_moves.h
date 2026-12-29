/* Resolve card effects that move, reveal or destroy cards. */
#ifndef GAME_OV002_RESOLVE_MOVES_H_
#define GAME_OV002_RESOLVE_MOVES_H_

#include "ov002_effect.h"

int Ov002_ResolveAddDeckChoiceToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveChooseGraveRecoveryOrReturn(Ov002Effect *effect);
int Ov002_ResolveDestroyAndCountForLifeChange(Ov002Effect *effect);
int Ov002_ResolveDestroyBattleDefender(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDestroyByExtremeStat(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDestroyCountedTargets(Ov002Effect *effect);
int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDestroySelectedSlots(Ov002Effect *effect);
int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDiscardChosenOpponentCard(Ov002Effect *effect);
int Ov002_ResolveDiscardDeclaredNameOrRandom(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDrawThenDiscard(Ov002Effect *effect);
int Ov002_ResolveDrawThenReturnHandCard(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveMillOpponentDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveNegateAndDestroyAcrossAreas(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRecoverGraveTargets(Ov002Effect *effect);
int Ov002_ResolveRecoverRemovedTargets(Ov002Effect *effect);
int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRemoveFittingSlotsOrBurySelf(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRemoveTargetFromPlay(Ov002Effect *effect);
int Ov002_ResolveReorderDeckTop(Ov002Effect *effect);
int Ov002_ResolveReturnFittingSlotsToHand(Ov002Effect *effect);
int Ov002_ResolveReturnGraveChoiceToDeck(Ov002Effect *effect);
int Ov002_ResolveReturnOfTheDoomed(Ov002Effect *effect);
int Ov002_ResolveReturnTargetToDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveReturnTargetToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveRevealAndTestForDestruction(Ov002Effect *effect);
int Ov002_ResolveRevealHiddenCards(Ov002Effect *effect);
int Ov002_ResolveRevealTargetBriefly(Ov002Effect *effect);
int Ov002_ResolveSearchDeckWithAutoSelection(Ov002Effect *effect);
int Ov002_ResolveSearchOrScaleAttackByCopyCount(Ov002Effect *effect);
int Ov002_ResolveSearchPolymerization(Ov002Effect *effect);
int Ov002_ResolveSendActiveSelfToGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveSendDeckChoiceToGrave(Ov002Effect *effect);
int Ov002_ResolveSetSpellFromDeck(Ov002Effect *effect);
int Ov002_ResolveShuffleGraveTargetsIntoDeck(Ov002Effect *effect);
int Ov002_ResolveSkipOpponentDraw(Ov002Effect *effect);
int Ov002_ResolveTemporarilyRemoveMonster(Ov002Effect *effect);

#endif /* GAME_OV002_RESOLVE_MOVES_H_ */
