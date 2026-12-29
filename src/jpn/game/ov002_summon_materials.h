/* Test and select tributes and other required cards for a summon. */
#ifndef GAME_OV002_SUMMON_MATERIALS_H_
#define GAME_OV002_SUMMON_MATERIALS_H_

#include "ov002_effect.h"

int Ov002_CanCompleteLevelSumFromSlots(int a, int b);
int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_ChooseExtraDeckSummonMaterials(void);
int Ov002_ChooseGateGuardianTributes(void);
int Ov002_ChooseLavaGolemTributes(void);
int Ov002_ChooseLowLevelOpposingTribute(void);
int Ov002_ChooseMultiSpecialSummonTributes(void);
int Ov002_ChoosePetitMothTribute(void);
int Ov002_ChooseSpecialSummonTribute(void);
int Ov002_ChooseSummonTributes(void);
int Ov002_ChooseThreeSummonTributes(void);
int Ov002_ChooseTributesForCard5097(void);
int Ov002_FilterAttackTribute(int player, int area, int index);
int Ov002_FilterEctoplasmerTribute(int player, int area, int index);
int Ov002_FilterExtraDeckSummonMaterial(int player, int area, int index);
int Ov002_FilterGateGuardianTribute(int player, int area, int index);
int Ov002_FilterHamonLordOfStrikingThunderSpell(int player, int area, int index);
int Ov002_FilterInfernoRecklessSummonMonster(int player, int area, int index);
int Ov002_FilterLavaGolemTribute(int player, int area, int index);
int Ov002_FilterLowLevelOpposingTribute(int player, int area, int index);
int Ov002_FilterMaterialForCard6600(int player, int area, int index);
int Ov002_FilterPairedSummonMaterial(int player, int area, int offset);
int Ov002_FilterPetitMothTribute(int player, int area, int index);
int Ov002_FilterRequestedTribute(int player, int area, int index);
int Ov002_FilterRequiredSummonMonster(int player, int area, int index);
int Ov002_FilterSpecialSummonTribute(int player, int area, int index);
int Ov002_FilterSpellTrapSummonMaterial(int player, int area, int index);
int Ov002_FilterSummonRemovalMonster(int player, int area, int index);
int Ov002_FilterSummonTribute(int player, int area, int index);
int Ov002_FilterTributeForCard5097(int player, int area, int index);
int Ov002_FilterTributeForCard6757(int player, int area, int index);
int Ov002_FilterUriaLordOfSearingFlamesTrap(int player, int area, int index);
int Ov002_FilterValkyrionTheMagnaWarriorTribute(int player, int area, int index);
int Ov002_GetSummonRemovalCountPerPass(int cardId);
int Ov002_HasAlternativeSummonTribute(int summoner, int cardId);
int Ov002_HasExtraDeckSummonMaterials(int player, int cardId);
int Ov002_HasLightAndDarkSummonMaterials(int player, int card);
int Ov002_HasLowLevelOpposingTribute(int player);
int Ov002_HasMothSummonTribute(int summoner, int cardId);
int Ov002_HasPairedSummonMaterials(int player, int cardId);
int Ov002_HasRequiredSpecialSummonTributes(int summoner, int cardId);
int Ov002_HasRequiredSummonMonster(int player, int cardId);
int Ov002_HasSpecialSummonTribute(int summoner, int cardId);
int Ov002_HasSpellTrapSummonMaterials(int player, int id);
int Ov002_HasSummonRemovalMaterials(int player, int card);
int Ov002_HasThreeSameTypeTributes(int player, int card);
int Ov002_HasTributesForCard5097(int player);
int Ov002_HasTributesForCard6757(int player, int cardId);
int Ov002_IsUnselectedStatTribute(Ov002Effect *effect, int player, int slot);
int Ov002_MatchesSpecialSummonTribute(int player, int area, int index);
int Ov002_RemoveSummonMaterials(void);
int Ov002_SendPairedSummonMaterials(void);
int Ov002_SendSpellTrapSummonMaterials(void);
int Ov002_TributeForValkyrionTheMagnaWarrior(void);

#endif /* GAME_OV002_SUMMON_MATERIALS_H_ */
