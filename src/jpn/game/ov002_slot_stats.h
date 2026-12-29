/* Read the card, position and current attributes of a field slot. */
#ifndef GAME_OV002_SLOT_STATS_H_
#define GAME_OV002_SLOT_STATS_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

int Ov002_CanChangeControl(int player, int slot, int cardId);
int Ov002_CanTurnMonsterFaceDown(int player);
int Ov002_CardHasAttribute(int cardId, int attribute);
int Ov002_FindFreeMonsterZone(int player);
int Ov002_FindFreeMonsterZoneUncapped(int player);
int Ov002_FindFreeSpellZone(int player);
int Ov002_FindSlotByCopy(int copy);
int Ov002_GetAreaEffectMask(int player, int area);
int Ov002_GetAreaViewMask(int player, int area);
int Ov002_GetCardCopyAt(int player, int area, int index);
int Ov002_GetLowestActiveSerial(int cardId);
int Ov002_GetLowestActiveSerialOf(int player, int cardId);
int Ov002_GetRawCardIdAt(int player, int area, int index);
int Ov002_GetSlotAttack(int player, int slot);
int Ov002_GetSlotAttribute(int player, int slot);
unsigned int Ov002_GetSlotAttributeMask(int player, int slot);
int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut);
int Ov002_GetSlotBaseAttack(int player, int slot);
int Ov002_GetSlotBaseDefense(int player, int slot);
int Ov002_GetSlotCardId(int player, int slot);
int Ov002_GetSlotCardIdBeforeAliases(int player, int slot);
int Ov002_GetSlotController(int player, int slot, int keptOnly);
int Ov002_GetSlotDefense(int player, int slot);
int Ov002_GetSlotLevel(int player, int slot);
int Ov002_GetSlotType(int player, int slot);
int Ov002_GetSlotTypeExceptSerial(int player, int slot, int exclude);
int Ov002_HasSpellZoneForCard(int player, int cardId);
void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value, int active);
void Ov002_InitSpellOrTrapSlot(int player, int slot, const Ov002CardWord *card, int faceUp);
int Ov002_IsCardActiveAt(int player, int slot, int cardId);
int Ov002_IsCardProhibited(int cardId, int copy);
int Ov002_IsCardVisible(int player, int area, int index);
int Ov002_IsControlChangeBlocked(int player, int slot);
int Ov002_IsEffectMonsterInSlot(int player, int slot);
int Ov002_IsEquipCardAt(int player, int slot, int cardId);
int Ov002_IsFaceUpEffectMonster(Ov002Effect *unusedEffect, int player, int slot);
int Ov002_IsCurrentFieldSpell(int cardId);
int Ov002_IsNormalMonsterInSlot(int player, int slot);
int Ov002_IsOtherCardOutsideOwnFieldZone(Ov002Effect *self, int player, int idx);
int Ov002_IsOwnOccupiedMonsterSlot(Ov002Effect *self, int player, int idx);
int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
int Ov002_IsSlotProhibited(int player, int slot);
int Ov002_IsTrapMonster(int player, int slot);
int Ov002_IsZoneEmptyAndUsable(int player, int slot);
int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
int Ov002_IsZoneUsable(int player, int slot);
int Ov002_SlotHasAttribute(int player, int slot, int bit);
int Ov002_SlotMatchesCardName(int player, int slot, int cardId);

#endif /* GAME_OV002_SLOT_STATS_H_ */
