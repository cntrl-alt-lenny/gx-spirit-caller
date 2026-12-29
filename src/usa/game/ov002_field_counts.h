/* Count cards and free zones on the field. */
#ifndef GAME_OV002_FIELD_COUNTS_H_
#define GAME_OV002_FIELD_COUNTS_H_

#include "game/types.h"

int Ov002_CountActiveAttackMonstersWithBattle(int player, int cardId);
int Ov002_CountActiveCards(int id);
int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);
int Ov002_CountActiveCardsOf(int player, int id, int except);
int Ov002_CountActiveMonstersIncludingBattle(int cardId);
int Ov002_CountActiveMonstersOfIncludingBattle(int player, int id);
int Ov002_CountActiveSpecialSummonsThisTurnById(int player, int cardId);
int Ov002_CountFaceUpCards(int cardId);
int Ov002_CountFaceUpCardsOf(int player, int id);
int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);
int Ov002_CountFaceUpMonstersOfAttribute(int player, int attribute);
int Ov002_CountFaceUpMonstersOfAttributeExcept(int player, int attribute, int exceptSlot);
int Ov002_CountFaceUpMonstersOfType(int player, int type);
int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
int Ov002_CountFaceUpMonstersWhere(int player, int (*test)(int cardId));
int Ov002_CountFaceUpSlotMatches(int player, int cardId);
int Ov002_CountFaceUpTraps(int player);
int Ov002_CountFieldCardsIncludingBattle(int player);
int Ov002_CountFreeMonsterZones(int player);
int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
int Ov002_CountFreeMonsterZonesUncapped(int player);
int Ov002_CountFreeSpellZones(int player);
int Ov002_CountMonsters(int player);
int Ov002_CountMonstersByFace(int player, int faceUp);
int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);
int Ov002_CountMonstersByPosition(u32 side, u32 battlePosition);
int Ov002_CountMonstersIncludingBattle(int player);
int Ov002_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);
int Ov002_CountOccupiedAttachments(int player, int targetSlot);
int Ov002_CountOtherFaceUpMonstersWithSameName(int player, int slot);
int Ov002_CountSetSpellTraps(int player);
int Ov002_CountSlotMatches(int player, int cardId);
int Ov002_CountSlotsPassingTest(int (*test)(int, int, int));
int Ov002_CountSpellsAndTraps(int a);
int Ov002_CountSpellsAndTrapsWithFilters(
        int player, int countFaceUp, int countFaceDown, int includeFieldZone);
s32 Ov002_CountTokensOnField(u32 side);
int Ov002_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
int Ov002_CountTributableMonstersOfType(int tributingPlayer, int type);
int Ov002_CountUnprohibitedSlotMatches(int player, int cardId);
int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);
int Ov002_HasActiveBackRowCard(int player, int cardId);
int Ov002_HasCompleteDestinyBoard(int player);
s32 Ov002_HasFaceUpNonLightMonster(s32 player);
int Ov002_HasFaceUpToon(int player);
int Ov002_HasFaceUpToonWorld(int arg);
int Ov002_HasNoLightDarkOrWindMonsterFaceUp(int player);

#endif /* GAME_OV002_FIELD_COUNTS_H_ */
