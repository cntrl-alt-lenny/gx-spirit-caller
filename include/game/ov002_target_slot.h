/* Test whether a field slot fits a card effect. */
#ifndef GAME_OV002_TARGET_SLOT_H_
#define GAME_OV002_TARGET_SLOT_H_

#include "ov002_effect.h"

int Ov002_FitsSlotDestroyAllOtherSpellTraps(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyFaceUpTargetByRule(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotDestroyFaceUpTrap(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOpposingCardTarget(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotDestroyOpposingSpellTrapTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOpposingSpellTraps(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOtherCardTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOtherFaceUpSpellTrap(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOtherSetCard(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestructibleCardTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotEquipTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotExchangeControl(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotFaceUpGroupEffect(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotFaceUpTargetByCardRule(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotMagicalDimension(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingAffectedCard(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingCardTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingFaceUpGroupEffect(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOtherAffectedCard(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOtherOwnAffectedCard(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOtherSpellTrap(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnFaceUpGroupEffect(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnFaceUpTargetByCardRule(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnLevelSumOrGroupExclusion(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotSpellCounterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotSpellOrSetDestruction(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTakeControlFaceUpByRule(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotTakeControlTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTargetOpposingSetCard(Ov002Effect *effect, int player, int slot);
int Ov002_IsDoubleSnareTargetId(int id);
int Ov002_IsVirusDestructionCandidate(Ov002Effect *effect, int player, int slot);

#endif /* GAME_OV002_TARGET_SLOT_H_ */
