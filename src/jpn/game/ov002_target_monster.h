/* Test monster slots for targeting, battle and tribute effects. */
#ifndef GAME_OV002_TARGET_MONSTER_H_
#define GAME_OV002_TARGET_MONSTER_H_

#include "ov002_effect.h"

int Ov002_FitsSlotCardAttachedToMonster(Ov002Effect *unusedEffect, int player, int slot);
int Ov002_FitsSlotDestroyAllMonsters(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyDefenceMonster(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotDestroyMonsterTarget(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotDestroyOpposingMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotDestroyOpposingUpToAttack(Ov002Effect *effect, int player, int idx);
int Ov002_FitsSlotFaceUpMonsterByStoredAttack(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingAttackPosition(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOpposingMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnAffectedMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnFaceUpMonsterByRule(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnMonsterByOwnerOrLink(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotOwnTokenOrSendableMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotRevealOpposingMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotSendSpecifiedOwnMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotSpecialSummonedMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTargetOpposingAttackMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTargetableOpposingMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTargetableOwnMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTributeForSpecialSummon(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTributeMonster(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTributeOrFollowUpTarget(Ov002Effect *effect, int player, int slot);
int Ov002_FitsSlotTributeOtherMonster(Ov002Effect *effect, int player, int targetSlot);
int Ov002_FitsSlotTurnMonsterFaceDown(Ov002Effect *effect, unsigned player, int slot);

#endif /* GAME_OV002_TARGET_MONSTER_H_ */
